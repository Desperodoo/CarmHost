"""
测试状态管理
负责管理测试的内存状态和日志
"""
import threading
import logging
from typing import Dict, List, Optional
from datetime import datetime


class FactoryTestState:
    """全局状态存储"""
    
    def __init__(self):
        self.tests = {}  # test_name -> {status, error_code}
        self.running_test = None  # 当前运行的测试
        self.log_messages = []  # 日志消息
        self.device_info = None  # 设备信息
        self.last_completed = None  # {index, status} 最近完成的测试，用于 UI 使能计算
        self.lock = threading.Lock()
    
    def update_test_status(self, test_name: str, status: str, error_code: Optional[int] = None):
        """更新测试状态"""
        with self.lock:
            if test_name not in self.tests:
                self.tests[test_name] = {"status": "initial"}
            
            self.tests[test_name]["status"] = status
            if error_code is not None:
                self.tests[test_name]["error_code"] = error_code
    
    def get_test_status(self, test_name: Optional[str] = None) -> Dict:
        """获取测试状态"""
        with self.lock:
            if test_name:
                return self.tests.get(test_name, {"status": "initial"}).copy()
            return self.tests.copy()
    
    def add_log(self, message: str, level: str = "info", test_name: Optional[str] = None):
        """添加日志"""
        with self.lock:
            log_entry = {
                "message": message,
                "level": level,
                "test_name": test_name,
                "timestamp": datetime.now().isoformat()
            }
            self.log_messages.append(log_entry)
            # 限制日志数量
            if len(self.log_messages) > 1000:
                self.log_messages = self.log_messages[-1000:]
    
    def get_logs(self, limit: int = 100, start_index: int = 0) -> List[Dict]:
        """获取日志"""
        with self.lock:
            # 如果指定了 start_index，返回从该索引开始的所有日志
            if start_index > 0:
                if start_index >= len(self.log_messages):
                    return []
                return self.log_messages[start_index:]
            
            # 否则返回最后 limit 条
            return self.log_messages[-limit:].copy()
    
    def clear_logs(self):
        """清除日志"""
        with self.lock:
            self.log_messages = []
