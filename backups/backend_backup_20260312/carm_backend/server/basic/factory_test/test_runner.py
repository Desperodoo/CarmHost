"""
测试运行器
负责执行测试进程
"""
import os
import time
import signal
import threading
import subprocess
import logging
from typing import Dict, List, Optional


class TestRunner:
    """测试执行器"""
    
    def __init__(self, test_config: Dict, ros2_config: Dict, log_callback, serial_check_callback=None, log_base_dir: Optional[str] = None):
        self.test_config = test_config
        self.ros2_config = ros2_config
        self.log_callback = log_callback
        self.serial_check_callback = serial_check_callback  # 串口检查回调函数
        self.log_base_dir = log_base_dir  # 测试日志根目录，按测试 id 分子目录，按时间戳建文件
        self.process = None
        self.running = False
        self.cancelled = False
        self.lock = threading.Lock()
    
    def check_process_running(self, executable_path: str) -> bool:
        """检查进程是否在运行"""
        return len(self._get_pids_by_executable(executable_path)) > 0

    def _get_pids_by_executable(self, executable_path: str) -> List[int]:
        """按可执行路径查找进程 PID 列表（用于恢复场景下无 process 句柄时停止进程）"""
        try:
            executable_name = os.path.basename(executable_path)
            result = subprocess.run(
                ['pgrep', '-f', executable_name],
                capture_output=True,
                text=True,
                timeout=5
            )
            if result.returncode != 0:
                return []
            return [int(pid) for pid in result.stdout.strip().split() if pid.strip()]
        except Exception as e:
            logging.error(f"[TestRunner] 按可执行路径查找进程失败: {e}")
            return []
    
    def run(self, param: Optional[str] = None) -> int:
        """运行测试，返回退出码"""
        skip_finally_cleanup = False  # 老化后台运行时保留 process，以便 stop() 可终止
        try:
            with self.lock:
                if self.running:
                    logging.warning("[TestRunner] 测试已在运行中")
                    return -1
                
                self.running = True
                self.cancelled = False
            
            # 构建命令
            executable = self.test_config['executable']
            timeout = self.test_config.get('timeout', 300)
            is_background = self.test_config.get('background', False)
            test_name = self.test_config['name']
            
            # 检查串口设备（如果需要）- 在 run 函数内检查，确保测试状态已设置为 running
            if self.test_config.get('requires_serial', False) and self.serial_check_callback:
                logging.info(f"[TestRunner] {test_name} 开始检查串口设备")
                result = self.serial_check_callback()
                if not result['success']:
                    # 串口设备查找失败，返回错误码 150
                    error_msg = result.get('message', '串口设备未找到')
                    self.log_callback(f"测试失败: {test_name} (串口设备未找到: {error_msg})")
                    logging.error(f"[TestRunner] {test_name} 串口设备检查失败: {error_msg}")
                    return 150
            
            # 检查可执行文件
            if not os.path.exists(executable):
                self.log_callback(f"错误: 可执行文件不存在: {executable}")
                return 147
            
            # 检查执行权限
            if not os.access(executable, os.X_OK):
                self.log_callback(f"警告: 设置执行权限: {executable}")
                os.chmod(executable, 0o755)
            
            # 构建命令
            cmd = [executable]
            if param:
                cmd.append(param)
            
            # ROS2 环境
            env = os.environ.copy()
            if self.ros2_config.get('enabled', True):
                setup_script = self.ros2_config.get('setup_script', '/usr/local/bin/carm_ws_ros2/install/setup.bash')
                # 使用 bash -c 来 source setup 脚本
                cmd_str = ' '.join(cmd)
                cmd = ['bash', '-c', f'source {setup_script} && {cmd_str}']
            
            # 日志文件路径（按测试 id 分子目录，按时间戳建文件）
            log_file_handle = None
            if self.log_base_dir:
                test_id = self.test_config.get('id', 'unknown')
                log_dir = os.path.join(self.log_base_dir, test_id)
                try:
                    os.makedirs(log_dir, exist_ok=True)
                    timestamp = time.strftime('%Y%m%d_%H%M%S')
                    log_path = os.path.join(log_dir, f'{timestamp}.log')
                    log_file_handle = open(log_path, 'w', encoding='utf-8')
                except OSError as e:
                    logging.warning(f"[TestRunner] 创建日志文件失败: {e}")
                    log_file_handle = None
            
            stdout_dst = log_file_handle if log_file_handle else subprocess.DEVNULL
            stderr_dst = subprocess.STDOUT if log_file_handle else subprocess.DEVNULL
            
            # 老化测试特殊处理：后台启动
            if is_background and test_name == "老化测试":
                self.log_callback(f"启动后台测试: {test_name} (参数: {param}小时)")
                
                self.process = subprocess.Popen(
                    cmd,
                    stdout=stdout_dst,
                    stderr=stderr_dst,
                    env=env,
                    start_new_session=True  # 创建新会话，脱离父进程
                )
                # 后台进程持有日志文件句柄，不关闭
                
                time.sleep(2)
                
                if self.check_process_running(executable):
                    self.log_callback(f"后台测试已启动: {test_name}")
                    skip_finally_cleanup = True
                    return -999  # 特殊返回码，表示后台运行中
                else:
                    self.log_callback(f"后台测试启动失败: {test_name}")
                    if log_file_handle:
                        try:
                            log_file_handle.close()
                        except OSError:
                            pass
                    self.process = None
                    return 154
            
            # 普通测试：前台运行，输出重定向到日志文件，前端只打关键信息
            self.log_callback(f"启动测试: {test_name}")
            self.process = subprocess.Popen(
                cmd,
                stdout=stdout_dst,
                stderr=stderr_dst,
                env=env,
                text=True,
                bufsize=1
            )
            
            try:
                if timeout > 0:
                    exit_code = self.process.wait(timeout=timeout)
                else:
                    exit_code = self.process.wait()
                return exit_code
            
            except subprocess.TimeoutExpired:
                self.log_callback(f"测试超时: {test_name}")
                self.stop()
                return 153
            
            finally:
                if log_file_handle:
                    try:
                        log_file_handle.close()
                    except OSError:
                        pass
        
        except Exception as e:
            logging.exception(e)
            self.log_callback(f"测试异常: {str(e)}")
            return 154
        
        finally:
            if not skip_finally_cleanup:
                with self.lock:
                    self.running = False
                    self.process = None
    
    def stop(self) -> bool:
        """停止测试。支持无 process 句柄的后台测试（如扫描恢复场景），按可执行路径查杀进程。"""
        try:
            with self.lock:
                is_background = self.test_config.get('background', False)
                process = self.process
                if process is not None:
                    if not self.running:
                        return False
                    self.cancelled = True
                    pid = self.process.pid
                else:
                    # 无 process 句柄（如扫描恢复的老化测试），仅后台测试可尝试按可执行路径杀进程
                    if not is_background:
                        return False
                    self.cancelled = True
                    pid = None

            if process is not None:
                # 有 process 句柄：按原逻辑发信号并等待
                try:
                    if is_background:
                        os.killpg(pid, signal.SIGINT)
                        logging.info(f"[TestRunner] 发送 SIGINT 到进程组 {pid}")
                    else:
                        process.send_signal(signal.SIGINT)
                        logging.info(f"[TestRunner] 发送 SIGINT 到进程 {pid}")
                except ProcessLookupError:
                    logging.warning(f"[TestRunner] 进程 {pid} 已不存在")

                try:
                    process.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    logging.warning(f"[TestRunner] 进程未响应 SIGINT，发送 SIGKILL")
                    try:
                        if is_background:
                            os.killpg(pid, signal.SIGKILL)
                        else:
                            process.kill()
                    except ProcessLookupError:
                        pass
                    process.wait()

                with self.lock:
                    self.running = False
                    self.process = None
            else:
                # 无 process：按可执行路径查找并杀进程组
                executable = self.test_config.get('executable')
                if not executable:
                    with self.lock:
                        self.running = False
                    logging.warning("[TestRunner] 无 process 且无可执行路径，仅清除状态")
                    return True
                pids = self._get_pids_by_executable(executable)
                if not pids:
                    with self.lock:
                        self.running = False
                    logging.info("[TestRunner] 未找到对应进程，仅清除状态")
                    return True
                for p in pids:
                    try:
                        os.killpg(p, signal.SIGINT)
                        logging.info(f"[TestRunner] 发送 SIGINT 到进程组 {p}（按可执行路径）")
                    except (ProcessLookupError, PermissionError):
                        pass
                try:
                    time.sleep(10)
                except Exception:
                    pass
                # 若仍存在则 SIGKILL
                still = self._get_pids_by_executable(executable)
                for p in still:
                    try:
                        os.killpg(p, signal.SIGKILL)
                    except (ProcessLookupError, PermissionError):
                        pass
                with self.lock:
                    self.running = False

            logging.info("[TestRunner] 测试已停止")
            return True
        except Exception as e:
            logging.error(f"[TestRunner] 停止测试失败: {e}")
            return False
    
    def is_running(self) -> bool:
        """检查是否正在运行"""
        with self.lock:
            return self.running
