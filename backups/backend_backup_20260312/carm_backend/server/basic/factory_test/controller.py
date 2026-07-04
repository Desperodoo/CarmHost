"""
工厂测试控制器
主控制类，协调各个模块完成测试功能
"""
import os
import re
import time
import threading
import subprocess
import logging
import glob
import zipfile
import io
from datetime import datetime
from typing import Dict, List, Optional, Tuple

from .config_manager import ConfigManager
from .state_manager import StateManager
from .test_state import FactoryTestState
from .test_runner import TestRunner
from .utils import get_latest_file


class FactoryTestController:
    """工厂测试控制器 - 主控制类"""
    
    def __init__(self, config_path: str):
        self.config_manager = ConfigManager(config_path)
        
        paths = self.config_manager.get_paths()
        self.state_manager = StateManager(
            paths.get('status_dir', '/home/cvte/fact_accept_data/test_status/'),
            paths.get('device_info', '/home/cvte/fact_accept_data/device_info.txt'),
            self.config_manager
        )
        
        self.state = FactoryTestState()
        self.test_runners = {}  # test_name -> TestRunner
        self.lock = threading.Lock()
        self._aging_monitor_active = False  # 防止重复启动老化监控线程
        
        # 加载设备信息
        device_info = self.state_manager.load_device_info()
        if device_info:
            self.state.device_info = device_info
        
        # 扫描测试状态
        self.scan_test_status()
        
        logging.info("[FactoryTestController] 初始化完成")
    
    def start_test(self, test_name: str, params: Optional[Dict] = None) -> Dict:
        """启动测试"""
        try:
            with self.lock:
                # 检查是否有测试在运行
                if self.state.running_test:
                    return {"success": False, "message": "已有测试在运行中"}
                
                # 获取测试配置
                test_config = self.config_manager.get_test_config(test_name)
                if not test_config:
                    return {"success": False, "message": f"测试配置不存在: {test_name}"}
                
                # 获取参数
                param = params.get('param') if params else None
                
                # 创建测试运行器
                ros2_config = self.config_manager.get_ros2_config()
                # 传递串口检查回调函数（如果需要）
                serial_check_callback = None
                if test_config.get('requires_serial', False):
                    serial_check_callback = self._setup_serial_permissions
                
                paths = self.config_manager.get_paths()
                log_base_dir = paths.get('test_log_dir')
                
                runner = TestRunner(
                    test_config,
                    ros2_config,
                    lambda msg: self._log_callback(msg, test_name),
                    serial_check_callback=serial_check_callback,
                    log_base_dir=log_base_dir
                )
                
                self.test_runners[test_name] = runner
                self.state.running_test = test_name
                self.state.update_test_status(test_name, "running")

                # 检查是否需要后台运行
                is_background = test_config.get('background', False)
                
                # 在新线程中运行测试
                def run_test_thread():
                    skip_clear_running = False  # 老化测试后台运行时由 monitor 负责清除，此处不清
                    try:
                        # 运行测试（串口检查已在 run 函数内进行）
                        exit_code = runner.run(param)
                        
                        # 老化测试特殊处理
                        if exit_code == -999:
                            # 后台运行中，启动监控线程；running_test 保持，由 monitor 结束时清除
                            self._log_callback(f"老化测试已在后台启动，开始监控", test_name)
                            self._start_aging_test_monitor(test_name, runner)
                            skip_clear_running = True
                            return
                        
                        # 检查是否是用户主动取消
                        # 如果是取消的，stop_test() 已经将状态设置为 initial 并记录了日志，不需要再更新
                        if runner.cancelled:
                            return
                        
                        # 更新状态并记录日志
                        if exit_code == 0:
                            self.state.update_test_status(test_name, "passed")
                            self.state_manager.save_test_result(test_name, True)
                            self._set_last_completed(test_name, "passed")
                            self._log_callback(f"测试通过: {test_name}", test_name)
                            
                            # 重复定位精度测试特殊处理：读取并显示误差报告
                            if test_name == "重复定位精度测试":
                                self._read_repeat_accuracy_data(test_name)
                            # 跟踪测试特殊处理：读取并显示误差报告
                            elif test_name == "跟踪测试":
                                self._read_track_test_data(test_name)
                        else:
                            # 处理测试失败（包括串口检查失败的情况）
                            error_msg = self.config_manager.get_error_message(exit_code)
                            self.state.update_test_status(test_name, "failed", error_code=exit_code)
                            self.state_manager.save_test_result(test_name, False, error_code=exit_code)
                            self._set_last_completed(test_name, "failed")
                            self._log_callback(f"测试失败: {test_name} (退出码: {exit_code}, {error_msg})", test_name)
                    
                    finally:
                        if not skip_clear_running:
                            with self.lock:
                                if self.state.running_test == test_name:
                                    self.state.running_test = None
                
                # 后台测试使用 daemon 线程，前台测试使用普通线程
                thread = threading.Thread(target=run_test_thread, daemon=is_background)
                thread.start()
            
            if is_background:
                logging.info(f"[FactoryTestController] 后台测试已启动: {test_name}")
            
            return {"success": True, "message": "测试已启动", "test_name": test_name}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"启动测试失败: {str(e)}"}
    
    def stop_test(self, test_name: str) -> Dict:
        """停止测试"""
        try:
            with self.lock:
                if self.state.running_test != test_name:
                    return {"success": False, "message": "测试未在运行"}
                
                runner = self.test_runners.get(test_name)
                if not runner:
                    return {"success": False, "message": "测试运行器不存在"}
                
                success = runner.stop()
                if success:
                    self.state.running_test = None
                    
                    # 检查测试是否已经通过（有 .passed 文件）
                    test_status = self.state_manager.load_test_status(test_name)
                    if test_status['status'] == 'passed':
                        # 测试已通过，保持通过状态
                        self.state.update_test_status(test_name, "passed")
                    else:
                        # 测试未通过，检查当前内存中的状态
                        # 如果之前有 error_code（说明之前是 failed 状态），保持 failed 状态；否则重置为 initial
                        current_status_info = self.state.get_test_status(test_name)
                        error_code = current_status_info.get('error_code')
                        if error_code is not None:
                            # 之前是 failed 状态，保持 failed 状态并保留错误码
                            self.state.update_test_status(test_name, "failed", error_code=error_code)
                        else:
                            # 重置为 initial
                            self.state.update_test_status(test_name, "initial")
                    self._log_callback(f"测试已停止: {test_name}", test_name)
                    return {"success": True, "message": "测试已停止"}
                else:
                    self._log_callback(f"停止测试失败: {test_name}", test_name)
                    return {"success": False, "message": "停止测试失败"}
        
        except Exception as e:
            logging.exception(e)
            self._log_callback(f"停止测试异常: {test_name} - {str(e)}", test_name)
            return {"success": False, "message": f"停止测试失败: {str(e)}"}
    
    def get_test_status(self, test_name: Optional[str] = None) -> Dict:
        """获取测试状态（含 UI 派生状态：can_retest、can_start_test_names）"""
        try:
            tests = self.config_manager.get_all_tests()
            result = []
            
            for test_config in tests:
                name = test_config['name']
                status_info = self.state.get_test_status(name)
                
                test_item = {
                    "name": name,
                    "status": status_info.get("status", "initial"),
                    "error_code": status_info.get("error_code"),
                    "params": test_config.get('params', []),
                    "default_param": test_config.get('default_param'),
                    "standalone": test_config.get('standalone', False),
                }
                
                result.append(test_item)
            
            can_retest, can_start_test_names = self._compute_ui_state(result)
            
            return {
                "success": True,
                "tests": result,
                "can_retest": can_retest,
                "can_start_test_names": can_start_test_names
            }
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"获取测试状态失败: {str(e)}"}
    
    def _compute_ui_state(self, tests: List[Dict]) -> tuple:
        """
        计算 UI 派生状态：can_retest、can_start_test_names
        业务规则：按顺序执行（仅非 standalone 测试），standalone 测试随时可点；can_retest 仅看顺序项
        """
        if not tests:
            return False, []
        
        has_running = any(t.get("status") == "running" for t in tests)
        if has_running:
            return False, []
        
        standalone_set = set(self.config_manager.get_standalone_test_names())
        # 仅对非 standalone 测试判断“全部通过”
        sequential_tests = [t for t in tests if t["name"] not in standalone_set]
        all_passed_seq = not any(t.get("status") in ("failed", "initial") for t in sequential_tests)
        if all_passed_seq:
            can_retest = True
            names_seq = []
        else:
            can_retest = False
            # 顺序使能：只考虑非 standalone 的项
            def find_first_unpassed_idx() -> int:
                for i, t in enumerate(tests):
                    if t["name"] in standalone_set:
                        continue
                    if t.get("status") in ("failed", "initial"):
                        return i
                return -1
            
            first_unpassed = find_first_unpassed_idx()
            if first_unpassed == -1:
                names_seq = []
            else:
                names_seq = []
                last_completed = self.state.last_completed
                # 若最近完成的是 standalone，顺序逻辑不参考它
                if last_completed is not None:
                    idx = last_completed.get("index", -1)
                    if idx < 0 or idx >= len(tests) or tests[idx]["name"] in standalone_set:
                        last_completed = None
                    else:
                        curr = tests[idx]
                        status = last_completed.get("status", "")
                        if (status == "passed" and curr.get("status") != "passed") or \
                           (status == "failed" and curr.get("status") != "failed"):
                            last_completed = None
                
                if last_completed is None:
                    names_seq.append(tests[first_unpassed]["name"])
                else:
                    idx = last_completed["index"]
                    status = last_completed["status"]
                    for i in range(idx):
                        if tests[i]["name"] in standalone_set:
                            continue
                        if tests[i].get("status") in ("failed", "initial"):
                            names_seq.append(tests[i]["name"])
                    if status == "passed":
                        for i in range(idx + 1, len(tests)):
                            if tests[i]["name"] in standalone_set:
                                continue
                            if tests[i].get("status") in ("failed", "initial"):
                                names_seq.append(tests[i]["name"])
                                break
                    else:
                        if tests[idx].get("status") in ("failed", "initial"):
                            names_seq.append(tests[idx]["name"])
                        for i in range(idx + 1, len(tests)):
                            if tests[i]["name"] in standalone_set:
                                continue
                            if tests[i].get("status") in ("failed", "initial"):
                                names_seq.append(tests[i]["name"])
                                break
        
        # 独立测试：未在运行时始终可点
        names_standalone = [t["name"] for t in tests if t["name"] in standalone_set and t.get("status") != "running"]
        names = names_seq + names_standalone
        return can_retest, names
    
    def scan_test_status(self) -> Dict:
        """扫描并恢复测试状态"""
        try:
            status_map = self.state_manager.scan_all_status()
            
            # 更新状态
            for test_name, status_info in status_map.items():
                self.state.update_test_status(test_name, status_info['status'])
            
            # 清除最近完成记录（扫描后状态可能变化）
            self.state.last_completed = None
            
            # 特殊处理：检查老化测试是否在后台运行
            self._check_aging_test_running()
            
            logging.info(f"[FactoryTestController] 扫描到 {len(status_map)} 个测试状态")
            return {"success": True, "message": f"扫描到 {len(status_map)} 个测试状态"}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"扫描测试状态失败: {str(e)}"}
    
    def clear_test_results(self) -> Dict:
        """清除所有测试结果"""
        try:
            success = self.state_manager.clear_test_status()
            if success:
                # 重置状态
                self.state.tests = {}
                self.state.last_completed = None
                return {"success": True, "message": "测试结果已清除"}
            else:
                return {"success": False, "message": "清除测试结果失败"}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"清除测试结果失败: {str(e)}"}
    
    def save_device_info(self, device_info: Dict) -> Dict:
        """保存设备信息"""
        try:
            success = self.state_manager.save_device_info(device_info)
            if success:
                self.state.device_info = device_info
                return {"success": True, "message": "设备信息已保存"}
            else:
                return {"success": False, "message": "保存设备信息失败"}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"保存设备信息失败: {str(e)}"}
    
    def get_device_info(self) -> Dict:
        """获取设备信息"""
        try:
            device_info = self.state.device_info or self.state_manager.load_device_info()
            if device_info:
                return {"success": True, "device_info": device_info, "exists": True}
            else:
                return {"success": True, "device_info": None, "exists": False}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"获取设备信息失败: {str(e)}"}
    
    def get_logs(self, limit: int = 100, filtered: bool = False, start_index: int = 0) -> Dict:
        """
        获取日志
        Args:
            limit: 返回的最大日志数量
            filtered: 是否过滤技术性日志
            start_index: 起始索引（用于增量获取）
        """
        try:
            logs = self.state.get_logs(limit, start_index)
            if filtered:
                logs = [log for log in logs if self._should_show_log(log)]
            return {"success": True, "logs": logs, "total": len(self.state.log_messages)}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"获取日志失败: {str(e)}"}
    
    def _should_show_log(self, log: Dict) -> bool:
        """过滤技术性日志，只保留对用户有意义的条目"""
        message = log.get("message", "")
        if not isinstance(message, str):
            return True
        if "\x1b" in message or "[38;5;" in message:
            return False
        if message and message[0] == "[" and len(message) > 12:
            if re.match(r"^\[\d{2}:\d{2}:\d{2}\.\d+", message):
                return False
        technical_keywords = [
            "com_client", "start com_client", "Static Log Manager",
            "broadcast thread quit", "send thread quit", "heart broken",
            "CArmSingleCol destory", "CArmCommManager destory",
            "CommunicationClient destory", "CommunicationClient disconnected",
            "碰撞检测测试程序用法", "运行碰撞检测功能测试","服务端断开连接"
        ]
        for kw in technical_keywords:
            if kw in message:
                return False
        return True
    
    def clear_logs(self) -> Dict:
        """清除日志"""
        try:
            self.state.clear_logs()
            return {"success": True, "message": "日志已清除"}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"清除日志失败: {str(e)}"}
    
    # ==========================================
    # 私有辅助方法
    # ==========================================
    
    def _setup_serial_permissions(self) -> Dict:
        """设置串口权限"""
        try:
            # 查找串口设备
            serial_devices = glob.glob('/dev/ttyACM*')
            if not serial_devices:
                return {"success": False, "message": "未找到串口设备 (/dev/ttyACM*)"}
            
            logging.info(f"[FactoryTestController] 找到串口设备: {serial_devices}")
            
            # 后端以 root 运行，直接 chmod 无需 sudo
            all_serials = " ".join(serial_devices)
            cmd = ['chmod', '666'] + serial_devices
            
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=5)
            
            if result.returncode != 0:
                logging.warning(f"[FactoryTestController] 设置串口权限失败: {result.stderr}")
                return {"success": False, "message": "设置串口权限失败"}
            
            logging.info(f"[FactoryTestController] 串口权限已设置: {all_serials}")
            return {"success": True}
        
        except Exception as e:
            logging.error(f"[FactoryTestController] 设置串口权限异常: {e}")
            return {"success": False, "message": f"设置串口权限异常: {str(e)}"}
    
    def _check_aging_test_running(self):
        """检查老化测试是否在后台运行"""
        try:
            test_name = "老化测试"
            test_config = self.config_manager.get_test_config(test_name)
            if not test_config:
                return

            with self.lock:
                if self._aging_monitor_active:
                    return

            executable = test_config['executable']

            # 创建临时 runner 用于检查进程（恢复场景无 process 句柄，stop() 会按可执行路径杀进程）
            temp_runner = TestRunner(test_config, self.config_manager.get_ros2_config(), lambda msg: None)
            is_running = temp_runner.check_process_running(executable)

            if is_running:
                passed_path = self._get_passed_file_path(test_name)
                if not os.path.exists(passed_path):
                    with self.lock:
                        if self._aging_monitor_active:
                            return
                        self.state.update_test_status(test_name, "running")
                        self.state.running_test = test_name
                        self.test_runners[test_name] = temp_runner
                        # 恢复场景下 runner 无 process，标记为 running 以便 is_running() 一致
                        with temp_runner.lock:
                            temp_runner.running = True

                    logging.info(f"[FactoryTestController] 检测到老化测试正在后台运行，恢复监控")
                    self._start_aging_test_monitor(test_name, temp_runner)

        except Exception as e:
            logging.error(f"[FactoryTestController] 检查老化测试状态失败: {e}")
    
    def _start_aging_test_monitor(self, test_name: str, runner: TestRunner):
        """启动老化测试监控线程"""
        self._aging_monitor_active = True

        def monitor_thread():
            try:
                test_config = self.config_manager.get_test_config(test_name)
                if not test_config:
                    return

                executable = test_config['executable']
                passed_path = self._get_passed_file_path(test_name)

                logging.info(f"[AgingMonitor] 开始监控老化测试，passed文件: {passed_path}")
                monitor_start_time = time.time()
                last_hourly_log_time = monitor_start_time

                # 每 10 秒检查一次
                while True:
                    if runner.cancelled:
                        logging.info(f"[AgingMonitor] 检测到取消标志，监控提前退出")
                        break

                    time.sleep(10)

                    now = time.time()
                    if now - last_hourly_log_time >= 3600:
                        elapsed_hours = int((now - monitor_start_time) / 3600)
                        last_hourly_log_time = now
                        self._log_callback(
                            f"老化测试监控中，已运行约 {elapsed_hours} 小时",
                            test_name
                        )

                    has_passed = os.path.exists(passed_path)
                    if has_passed:
                        self._log_callback(f"老化测试完成: 测试通过", test_name)
                        self.state.update_test_status(test_name, "passed")
                        self._set_last_completed(test_name, "passed")
                        with self.lock:
                            if self.state.running_test == test_name:
                                self.state.running_test = None
                        logging.info(f"[AgingMonitor] 检测到 .passed 文件，监控结束")
                        break

                    is_running = runner.check_process_running(executable)
                    logging.debug(f"[AgingMonitor] 进程运行: {is_running}, passed文件: {has_passed}")

                    if not is_running:
                        if runner.cancelled:
                            logging.info(f"[AgingMonitor] 检测到用户主动停止，监控结束")
                        else:
                            self._log_callback(f"老化测试完成: 测试失败（进程异常退出，未生成 .passed 文件，错误码: 154）", test_name)
                            self.state.update_test_status(test_name, "failed", error_code=154)
                            self.state_manager.save_test_result(test_name, False, error_code=154)
                            self._set_last_completed(test_name, "failed")
                            with self.lock:
                                if self.state.running_test == test_name:
                                    self.state.running_test = None
                        logging.info(f"[AgingMonitor] 监控结束")
                        break

            except Exception as e:
                logging.exception(f"[AgingMonitor] 监控异常: {e}")
                self.state.update_test_status(test_name, "failed", error_code=154)
                self._set_last_completed(test_name, "failed")
                with self.lock:
                    if self.state.running_test == test_name:
                        self.state.running_test = None
            finally:
                self._aging_monitor_active = False

        monitor = threading.Thread(target=monitor_thread, daemon=True)
        monitor.start()
        logging.info(f"[FactoryTestController] 老化测试监控线程已启动")
    
    def _set_last_completed(self, test_name: str, status: str):
        """设置最近完成的测试（用于 UI 使能计算）"""
        tests = self.config_manager.get_all_tests()
        for i, tc in enumerate(tests):
            if tc.get("name") == test_name:
                self.state.last_completed = {"index": i, "status": status}
                return
        self.state.last_completed = None
    
    def _log_callback(self, message: str, test_name: Optional[str] = None):
        """日志回调 - 添加日志到状态"""
        self.state.add_log(message, test_name=test_name)
        logging.info(f"[{test_name}] {message}")
    
    def _get_passed_file_path(self, test_name: str) -> str:
        """获取测试通过状态文件的完整路径"""
        passed_file = self.state_manager.get_status_filename(test_name)
        return os.path.join(
            self.config_manager.get_paths().get('status_dir', '/home/cvte/fact_accept_data/test_status/'),
            passed_file
        )
    
    def _read_test_result_file(self, test_name: str, dir_path: str, file_pattern: str, report_title: str):
        """
        读取测试结果文件并显示报告
        
        Args:
            test_name: 测试名称
            dir_path: 文件目录路径
            file_pattern: 文件匹配模式
            report_title: 报告标题
        """
        try:
            latest_file = get_latest_file(dir_path, file_pattern)
            
            if not latest_file:
                self._log_callback(f"未找到{report_title}文件: {dir_path}", test_name)
                return
            
            with open(latest_file, 'r', encoding='utf-8') as f:
                content = f.read()
            
            if content:
                self._log_callback(f"{report_title}:", test_name)
                self._log_callback(f"{content}", test_name)
            else:
                self._log_callback(f"{report_title}文件为空: {latest_file}", test_name)
        
        except Exception as e:
            logging.error(f"[FactoryTestController] 读取{report_title}异常: {e}")
            self._log_callback(f"读取{report_title}异常: {e}", test_name)
    
    def _read_repeat_accuracy_data(self, test_name: str):
        """读取重复定位精度测试数据并显示误差报告"""
        paths = self.config_manager.get_paths()
        dir_path = paths.get('repeat_accuracy_results', '/home/cvte/fact_accept_data/repeat_accuracy/')
        self._read_test_result_file(test_name, dir_path, "error_summary_*.csv", "重复定位精度测试结果")
    
    def _read_track_test_data(self, test_name: str):
        """读取跟踪测试数据并显示误差报告"""
        paths = self.config_manager.get_paths()
        dir_path = paths.get('track_test_data', '/home/cvte/fact_accept_data/track_test/')
        self._read_test_result_file(test_name, dir_path, "*_error_log.csv", "跟踪测试误差报告")
    
    def retest_tests(self) -> Dict:
        """复测指定测试 - 删除碰撞检测测试、重复定位精度测试、跟踪测试的通过文件"""
        try:
            # 需要复测的测试列表
            retest_test_names = ["碰撞检测测试", "重复定位精度测试", "跟踪测试"]
            
            # 1. 检查所有测试是否都通过
            status_result = self.get_test_status()
            if not status_result['success']:
                return {"success": False, "message": "获取测试状态失败"}
            
            all_tests = status_result['tests']
            standalone_set = set(self.config_manager.get_standalone_test_names())
            # 复测条件：仅顺序项全部通过即可，独立测试（如夹爪）不参与
            all_passed = all(
                test.get('status') == 'passed'
                for test in all_tests
                if test.get('name') not in standalone_set
            )
            
            if not all_passed:
                return {"success": False, "message": "存在未通过的测试，无法进行复测"}
            
            # 2. 检查是否有测试正在运行
            if self.state.running_test:
                return {"success": False, "message": "有测试正在运行，无法进行复测"}
            
            # 3. 删除三个指定测试的通过文件
            deleted_tests = []
            for test_name in retest_test_names:
                success = self.state_manager.clear_test_status(test_name)
                if success:
                    # 更新状态为 initial
                    self.state.update_test_status(test_name, "initial")
                    deleted_tests.append(test_name)
                    self._log_callback(f"已删除 {test_name} 的通过文件", test_name)
            
            if not deleted_tests:
                return {"success": False, "message": "未删除任何测试的通过文件"}
            
            # 4. 重新扫描测试状态（确保状态同步）
            self.scan_test_status()
            
            return {
                "success": True, 
                "message": f"复测准备完成，已删除 {len(deleted_tests)} 个测试的通过文件",
                "deleted_tests": deleted_tests
            }
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"复测准备失败: {str(e)}"}
    
    def start_auto_test_mode(self) -> Dict:
        """启动一键启动模式 - 查找第一个未通过的测试（跳过零点设置测试）"""
        try:
            # 检查是否有测试在运行
            if self.state.running_test:
                return {"success": False, "message": "有测试正在运行，无法启动一键测试"}
            
            # 查找第一个未通过的测试（跳过零点设置测试）
            next_test = self._find_next_auto_test()
            
            if next_test is None:
                return {"success": False, "message": "所有测试（除零点测试外）已完成，无需启动"}
            
            return {
                "success": True,
                "message": "一键启动模式已启动",
                "test_name": next_test['name'],
                "test_index": next_test['index']
            }
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"启动一键测试失败: {str(e)}"}
    
    def stop_auto_test_mode(self) -> Dict:
        """停止一键启动模式"""
        try:
            # 这里主要是前端状态管理，后端只需要返回成功
            return {"success": True, "message": "一键启动模式已停止"}
        
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"停止一键测试失败: {str(e)}"}
    
    def get_auto_next_test(self, completed_index: int) -> Dict:
        """
        一键启动模式：根据已完成测试索引，获取下一个待启动的测试
        返回 { done, test_name?, test_index?, is_aging_test? }
        """
        try:
            next_test = self._find_next_auto_test(completed_index + 1)
            if next_test is None:
                return {"success": True, "done": True}
            return {
                "success": True,
                "done": False,
                "test_name": next_test['name'],
                "test_index": next_test['index'],
                "is_aging_test": next_test['name'] == "老化测试"
            }
        except Exception as e:
            logging.exception(e)
            return {"success": False, "message": f"获取下一个测试失败: {str(e)}"}
    
    def _find_next_auto_test(self, start_index: int = 0) -> Optional[Dict]:
        """查找下一个需要测试的项目（跳过零点设置测试）"""
        try:
            status_result = self.get_test_status()
            if not status_result['success']:
                return None
            
            tests = status_result['tests']
            
            standalone_set = set(self.config_manager.get_standalone_test_names())
            for i in range(start_index, len(tests)):
                test = tests[i]
                test_name = test['name']
                
                # 跳过零点设置测试
                if test_name == "零点设置测试":
                    continue
                # 跳过独立测试，一键启动不启动独立测试
                if test_name in standalone_set:
                    continue
                
                # 检查是否已完全通过
                status = test.get('status', 'initial')
                if status != 'passed':
                    return {"name": test_name, "index": i}
            
            return None  # 没有更多测试需要执行
        
        except Exception as e:
            logging.exception(e)
            return None
    
    def export_data(self) -> Tuple[io.BytesIO, str]:
        """
        导出测试数据为zip文件
        
        Returns:
            Tuple[io.BytesIO, str]: (zip文件buffer, 文件名)
        
        Raises:
            FileNotFoundError: 如果数据目录不存在
            Exception: 如果创建zip失败
        """
        try:
            paths = self.config_manager.get_paths()
            repeat_accuracy_path = paths.get('repeat_accuracy_results', '/home/cvte/fact_accept_data/repeat_accuracy/')
            track_test_path = paths.get('track_test_data', '/home/cvte/fact_accept_data/track_test/')
            
            # 规范化路径（去除末尾斜杠）
            repeat_accuracy_path = os.path.normpath(repeat_accuracy_path)
            track_test_path = os.path.normpath(track_test_path)
            
            # 检查目录是否存在
            if not os.path.exists(repeat_accuracy_path) and not os.path.exists(track_test_path):
                raise FileNotFoundError("数据目录不存在：重复定位精度测试和跟踪测试数据目录都不存在")
            
            # 创建内存中的zip文件
            buffer = io.BytesIO()
            timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
            filename = f"factory_test_data_{timestamp}.zip"
            
            with zipfile.ZipFile(buffer, 'w', zipfile.ZIP_DEFLATED) as zipf:
                # 添加重复定位精度测试数据
                if os.path.exists(repeat_accuracy_path):
                    self._log_callback(f"正在打包重复定位精度测试数据")
                    for root, dirs, files in os.walk(repeat_accuracy_path):
                        for file in files:
                            file_path = os.path.join(root, file)
                            try:
                                # 计算在ZIP文件中的相对路径（相对于源目录）
                                arcname = os.path.relpath(file_path, repeat_accuracy_path)
                                zipf.write(file_path, f"repeat_accuracy/{arcname}")
                                logging.debug(f"[export_data] 已添加文件: {file_path} -> repeat_accuracy/{arcname}")
                            except (OSError, IOError) as e:
                                logging.warning(f"[export_data] 跳过文件（无法读取）: {file_path}, 错误: {e}")
                                continue
                
                # 添加跟踪测试数据
                if os.path.exists(track_test_path):
                    self._log_callback(f"正在打包跟踪测试数据")
                    for root, dirs, files in os.walk(track_test_path):
                        for file in files:
                            file_path = os.path.join(root, file)
                            try:
                                # 计算在ZIP文件中的相对路径（相对于源目录）
                                arcname = os.path.relpath(file_path, track_test_path)
                                zipf.write(file_path, f"track_test/{arcname}")
                                logging.debug(f"[export_data] 已添加文件: {file_path} -> track_test/{arcname}")
                            except (OSError, IOError) as e:
                                logging.warning(f"[export_data] 跳过文件（无法读取）: {file_path}, 错误: {e}")
                                continue
            
            buffer.seek(0)
            self._log_callback(f"数据导出成功，文件名: {filename}", None)
            logging.info(f"[FactoryTestController] 导出数据成功: {filename}, 大小: {buffer.getbuffer().nbytes} 字节")
            
            return buffer, filename
        
        except FileNotFoundError:
            # 重新抛出FileNotFoundError，让API层处理
            raise
        except Exception as e:
            logging.exception(e)
            self._log_callback(f"导出数据失败: {str(e)}", None)
            raise


# ==========================================
# 全局控制器实例
# ==========================================
_controller_instance = None
_controller_lock = threading.Lock()


def get_factory_test_controller(config_path: str = None) -> FactoryTestController:
    """获取工厂测试控制器单例"""
    global _controller_instance
    
    if _controller_instance is None:
        with _controller_lock:
            if _controller_instance is None:
                if config_path is None:
                    # 获取 server 包的根目录
                    # server/basic/factory_test/controller.py -> server/
                    current_dir = os.path.dirname(os.path.abspath(__file__))
                    # 向上寻找 config 目录，假设标准结构: .../carm_backend/server/basic/factory_test
                    # 目标: .../carm_backend/config/factory_test_config.json
                    
                    # 1. 先定位到 carm_backend 根目录
                    backend_root = os.path.abspath(os.path.join(current_dir, '../../../'))
                    
                    # 2. 拼接配置路径
                    config_path = os.path.join(backend_root, 'config', 'factory_test_config.json')
                _controller_instance = FactoryTestController(config_path)
    
    return _controller_instance
