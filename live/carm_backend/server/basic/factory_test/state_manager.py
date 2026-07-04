"""
状态持久化管理器
负责测试状态和设备信息的持久化存储
"""
import os
import json
import threading
import logging
from typing import Dict, Optional
from datetime import datetime


class StateManager:
    """测试状态持久化管理器"""
    
    def __init__(self, status_dir: str, device_info_path: str, config_manager):
        self.status_dir = status_dir
        self.device_info_path = device_info_path
        self.config_manager = config_manager
        self.lock = threading.Lock()
        self._ensure_directories()
    
    def _ensure_directories(self):
        """确保目录存在"""
        try:
            os.makedirs(self.status_dir, exist_ok=True)
            device_info_dir = os.path.dirname(self.device_info_path)
            if device_info_dir:  # 避免空路径导致错误
                os.makedirs(device_info_dir, exist_ok=True)
        except Exception as e:
            logging.error(f"[StateManager] 创建目录失败: {e}")
    
    def save_test_result(self, test_name: str, passed: bool, error_code: Optional[int] = None) -> bool:
        """保存测试结果"""
        try:
            with self.lock:
                filename = self.get_status_filename(test_name)
                filepath = os.path.join(self.status_dir, filename)
                
                if passed:
                    # 创建 .passed 文件
                    with open(filepath, 'w', encoding='utf-8') as f:
                        f.write(f"{datetime.now().isoformat()}\n")
                    logging.info(f"[StateManager] 保存测试结果: {test_name} -> 通过")
                else:
                    # 删除 .passed 文件（如果存在）
                    if os.path.exists(filepath):
                        os.remove(filepath)
                    logging.info(f"[StateManager] 保存测试结果: {test_name} -> 失败 (错误码={error_code})")
                
                return True
        except Exception as e:
            logging.error(f"[StateManager] 保存测试结果失败: {e}")
            return False
    
    def load_test_status(self, test_name: str) -> Dict:
        """加载测试状态"""
        try:
            with self.lock:
                filename = self.get_status_filename(test_name)
                filepath = os.path.join(self.status_dir, filename)
                
                if os.path.exists(filepath):
                    with open(filepath, 'r', encoding='utf-8') as f:
                        timestamp = f.read().strip()
                    return {"status": "passed", "timestamp": timestamp}
                else:
                    return {"status": "initial", "timestamp": None}
        except Exception as e:
            logging.error(f"[StateManager] 加载测试状态失败: {e}")
            return {"status": "initial", "timestamp": None}
    
    def scan_all_status(self) -> Dict[str, Dict]:
        """
        扫描所有测试状态
        返回的 key 是测试名称（中文）
        """
        try:
            with self.lock:
                results = {}
                if not os.path.exists(self.status_dir):
                    return results
                
                # 获取 ID 到名称的映射
                id_to_name = self.config_manager.get_id_to_name_mapping()
                
                for filename in os.listdir(self.status_dir):
                    if filename.endswith('.passed'):
                        filepath = os.path.join(self.status_dir, filename)
                        with open(filepath, 'r', encoding='utf-8') as f:
                            timestamp = f.read().strip()
                        
                        # 解析文件名：test_id.passed
                        test_id = filename.replace('.passed', '')
                        
                        # 转换为测试名称
                        test_name = id_to_name.get(test_id, test_id)
                        results[test_name] = {"status": "passed", "timestamp": timestamp}
                
                logging.info(f"[StateManager] 扫描到 {len(results)} 个已通过的测试")
                return results
        except Exception as e:
            logging.error(f"[StateManager] 扫描测试状态失败: {e}")
            return {}
    
    def clear_test_status(self, test_name: Optional[str] = None) -> bool:
        """清除测试状态"""
        try:
            with self.lock:
                if test_name:
                    # 清除特定测试
                    filename = self.get_status_filename(test_name)
                    filepath = os.path.join(self.status_dir, filename)
                    if os.path.exists(filepath):
                        os.remove(filepath)
                    logging.info(f"[StateManager] 清除测试状态: {test_name}")
                else:
                    # 清除所有测试
                    if os.path.exists(self.status_dir):
                        for filename in os.listdir(self.status_dir):
                            if filename.endswith('.passed'):
                                os.remove(os.path.join(self.status_dir, filename))
                    logging.info("[StateManager] 清除所有测试状态")
                
                return True
        except Exception as e:
            logging.error(f"[StateManager] 清除测试状态失败: {e}")
            return False
    
    def save_device_info(self, device_info: Dict) -> bool:
        """保存设备信息"""
        try:
            with self.lock:
                with open(self.device_info_path, 'w', encoding='utf-8') as f:
                    json.dump(device_info, f, ensure_ascii=False, indent=2)
                logging.info(f"[StateManager] 保存设备信息: {device_info}")
                return True
        except Exception as e:
            logging.error(f"[StateManager] 保存设备信息失败: {e}")
            return False
    
    def load_device_info(self) -> Optional[Dict]:
        """加载设备信息"""
        try:
            with self.lock:
                if not os.path.exists(self.device_info_path):
                    return None
                
                with open(self.device_info_path, 'r', encoding='utf-8') as f:
                    device_info = json.load(f)
                logging.info(f"[StateManager] 加载设备信息: {device_info}")
                return device_info
        except Exception as e:
            logging.error(f"[StateManager] 加载设备信息失败: {e}")
            return None
    
    def get_status_filename(self, test_name: str) -> str:
        """
        获取状态文件名
        使用测试 ID（英文）
        """
        # 从配置管理器获取测试 ID
        test_id = self.config_manager.get_test_id(test_name)
        
        # 如果找不到 ID，使用安全的名称作为后备
        if not test_id:
            test_id = test_name.replace("/", "_").replace(" ", "_")
        
        return f"{test_id}.passed"
