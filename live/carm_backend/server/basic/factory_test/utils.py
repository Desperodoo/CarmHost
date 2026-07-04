"""
工具函数
提供通用的辅助功能
"""
import os
import glob
import logging
from typing import Optional


def get_latest_file(directory: str, pattern: str) -> Optional[str]:
    """
    获取目录中最新的文件
    
    Args:
        directory: 目录路径
        pattern: 文件匹配模式（如 "*_error_log.csv"）
    
    Returns:
        最新文件的完整路径，如果没有找到则返回 None
    """
    try:
        if not os.path.exists(directory):
            return None
        
        # 使用 glob 查找匹配的文件
        search_pattern = os.path.join(directory, pattern)
        files = glob.glob(search_pattern)
        
        if not files:
            return None
        
        # 按修改时间排序，返回最新的文件
        latest_file = max(files, key=os.path.getmtime)
        return latest_file
    
    except Exception as e:
        logging.error(f"[Utils] 获取最新文件失败: {e}")
        return None
