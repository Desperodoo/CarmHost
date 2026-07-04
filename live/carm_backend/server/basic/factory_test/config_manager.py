"""
配置管理器
负责加载和管理工厂测试配置文件
"""
import os
import json
import threading
import logging
from typing import Dict, List, Optional


class ConfigManager:
    """配置文件管理器"""
    
    def __init__(self, config_path: str):
        self.config_path = config_path
        self.config = {}
        self.lock = threading.Lock()
        self.load_config()
    
    def load_config(self) -> bool:
        """加载配置文件"""
        try:
            with self.lock:
                if not os.path.exists(self.config_path):
                    logging.warning(f"[ConfigManager] 配置文件不存在: {self.config_path}，使用默认配置")
                    self.config = self._get_default_config()
                    return False
                
                with open(self.config_path, 'r', encoding='utf-8') as f:
                    self.config = json.load(f)
                
                logging.info(f"[ConfigManager] 配置加载成功: {self.config_path}")
                return True
        except Exception as e:
            logging.error(f"[ConfigManager] 配置加载失败: {e}")
            self.config = self._get_default_config()
            return False
    
    def reload_config(self) -> bool:
        """重新加载配置"""
        logging.info("[ConfigManager] 重新加载配置...")
        return self.load_config()
    
    def get_test_config(self, test_name: str) -> Optional[Dict]:
        """获取测试配置"""
        with self.lock:
            tests = self.config.get('tests', [])
            for test in tests:
                if test.get('name') == test_name:
                    return test.copy()
            return None
    
    def get_test_id(self, test_name: str) -> Optional[str]:
        """获取测试 ID（英文标识符）"""
        with self.lock:
            tests = self.config.get('tests', [])
            for test in tests:
                if test.get('name') == test_name:
                    return test.get('id', test_name)
            return None
    
    def get_test_name_by_id(self, test_id: str) -> Optional[str]:
        """通过 ID 获取测试名称"""
        with self.lock:
            tests = self.config.get('tests', [])
            for test in tests:
                if test.get('id') == test_id:
                    return test.get('name')
            return None
    
    def get_id_to_name_mapping(self) -> Dict[str, str]:
        """获取 ID 到名称的映射"""
        with self.lock:
            mapping = {}
            tests = self.config.get('tests', [])
            for test in tests:
                test_id = test.get('id')
                test_name = test.get('name')
                if test_id and test_name:
                    mapping[test_id] = test_name
            return mapping
    
    def get_all_tests(self) -> List[Dict]:
        """获取所有测试配置"""
        with self.lock:
            return self.config.get('tests', []).copy()
    
    def get_standalone_test_names(self) -> List[str]:
        """获取独立测试名称列表（standalone: true 的测试，不参与顺序使能/复测/一键启动）"""
        with self.lock:
            names = []
            for test in self.config.get('tests', []):
                if test.get('standalone') is True and test.get('name'):
                    names.append(test['name'])
            return names
    
    def get_error_message(self, error_code: int) -> str:
        """获取错误消息"""
        with self.lock:
            error_codes = self.config.get('error_codes', {})
            return error_codes.get(str(error_code), f"未知错误码: {error_code}")
    
    def get_error_codes(self) -> Dict:
        """获取所有错误码映射"""
        with self.lock:
            return self.config.get('error_codes', {}).copy()
    
    def get_ros2_config(self) -> Dict:
        """获取 ROS2 配置"""
        with self.lock:
            return self.config.get('ros2', {}).copy()
    
    def get_ssh_config(self) -> Dict:
        """获取 SSH 配置"""
        with self.lock:
            return self.config.get('ssh', {}).copy()
    
    def get_paths(self) -> Dict:
        """获取路径配置"""
        with self.lock:
            return self.config.get('paths', {}).copy()
    
    def _get_default_config(self) -> Dict:
        """获取默认配置"""
        return {
            "tests": [],
            "error_codes": {},
            "ros2": {"enabled": True, "setup_script": "/usr/local/bin/carm_ws_ros2/install/setup.bash"},
            "paths": {
                "status_dir": "/home/cvte/fact_accept_data/test_status/",
                "device_info": "/home/cvte/fact_accept_data/device_info.txt"
            }
        }
