"""
工厂测试 HTTP API 接口
提供 REST API 接口和 SSE 实时推送
"""
import json
import time
import logging
from functools import wraps
from urllib.parse import quote
from flask import request, Response, stream_with_context
import server
from basic.factory_test import get_factory_test_controller

# ==========================================
# 装饰器
# ==========================================
def require_factory_test(f):
    """装饰器：获取工厂测试控制器"""
    @wraps(f)
    def wrapper(*args, **kwargs):
        try:
            controller = get_factory_test_controller()
            return f(controller, *args, **kwargs)
        except Exception as e:
            logging.exception(e)
            return server.failed(f'工厂测试控制器初始化失败: {str(e)}')
    return wrapper

# ==========================================
# REST API 接口
# ==========================================

@server.app.route('/api/factory-test/start', methods=['POST', 'OPTIONS'], endpoint='factory_test_start')
@require_factory_test
def start_test(controller):
    """启动测试"""
    try:
        body = request.get_json(silent=True) or {}
        test_name = body.get('test_name')
        params = body.get('params')
        
        if not test_name:
            return server.failed('测试名称不能为空')
        
        result = controller.start_test(test_name, params)
        
        if result['success']:
            return server.successed(result['message'])
        else:
            return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'启动测试失败: {str(e)}')

@server.app.route('/api/factory-test/stop', methods=['POST', 'OPTIONS'], endpoint='factory_test_stop')
@require_factory_test
def stop_test(controller):
    """停止测试"""
    try:
        body = request.get_json(silent=True) or {}
        test_name = body.get('test_name')
        
        if not test_name:
            return server.failed('测试名称不能为空')
        
        result = controller.stop_test(test_name)
        
        if result['success']:
            return server.successed(result['message'])
        else:
            return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'停止测试失败: {str(e)}')

@server.app.route('/api/factory-test/status', methods=['GET', 'OPTIONS'], endpoint='factory_test_get_status')
@require_factory_test
def get_status(controller):
    """获取测试状态"""
    try:
        result = controller.get_test_status()
        
        if result['success']:
            return server.successed(body={'data': result})
        else:
            return server.failed(result.get('message', '获取状态失败'))
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'获取状态失败: {str(e)}')

@server.app.route('/api/factory-test/scan', methods=['POST', 'OPTIONS'], endpoint='factory_test_scan')
@require_factory_test
def scan_status(controller):
    """扫描测试状态"""
    try:
        result = controller.scan_test_status()
        
        if result['success']:
            return server.successed(result['message'])
        else:
            return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'扫描状态失败: {str(e)}')

@server.app.route('/api/factory-test/clear', methods=['POST', 'OPTIONS'], endpoint='factory_test_clear')
@require_factory_test
def clear_results(controller):
    """清除测试结果"""
    try:
        result = controller.clear_test_results()
        
        if result['success']:
            return server.successed(result['message'])
        else:
            return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'清除结果失败: {str(e)}')

@server.app.route('/api/factory-test/device-info', methods=['GET', 'POST', 'OPTIONS'], endpoint='factory_test_device_info')
@require_factory_test
def device_info(controller):
    """设备信息接口"""
    try:
        if request.method == 'GET':
            # 获取设备信息
            result = controller.get_device_info()
            if result['success']:
                return server.successed(body={'data': result})
            else:
                return server.failed(result.get('message', '获取设备信息失败'))
        
        elif request.method == 'POST':
            # 保存设备信息
            body = request.get_json(silent=True) or {}
            batch_number = body.get('batch_number')
            machine_number = body.get('machine_number')
            
            if not batch_number or not machine_number:
                return server.failed('批次号和机器编号不能为空')
            
            device_info_data = {
                'batch_number': batch_number,
                'machine_number': machine_number,
                'timestamp': time.time()
            }
            
            result = controller.save_device_info(device_info_data)
            
            if result['success']:
                return server.successed(result['message'])
            else:
                return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'设备信息操作失败: {str(e)}')

@server.app.route('/api/factory-test/logs', methods=['GET', 'OPTIONS'], endpoint='factory_test_get_logs')
@require_factory_test
def get_logs(controller):
    """获取日志"""
    try:
        limit = request.args.get('limit', 100, type=int)
        filtered = request.args.get('filtered', 'true').lower() == 'true'
        result = controller.get_logs(limit, filtered=filtered)
        
        if result['success']:
            return server.successed(body={'data': result})
        else:
            return server.failed(result.get('message', '获取日志失败'))
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'获取日志失败: {str(e)}')

@server.app.route('/api/factory-test/logs/clear', methods=['POST', 'OPTIONS'], endpoint='factory_test_clear_logs')
@require_factory_test
def clear_logs(controller):
    """清除日志"""
    try:
        result = controller.clear_logs()
        
        if result['success']:
            return server.successed(result['message'])
        else:
            return server.failed(result.get('message', '清除日志失败'))
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'清除日志失败: {str(e)}')

@server.app.route('/api/factory-test/config', methods=['GET', 'OPTIONS'], endpoint='factory_test_get_config')
@require_factory_test
def get_config(controller):
    """获取配置"""
    try:
        tests = controller.config_manager.get_all_tests()
        error_codes = controller.config_manager.get_error_codes()
        
        return server.successed(body={
            'data': {
                'tests': tests,
                'error_codes': error_codes
            }
        })
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'获取配置失败: {str(e)}')

@server.app.route('/api/factory-test/config/reload', methods=['POST', 'OPTIONS'], endpoint='factory_test_reload_config')
@require_factory_test
def reload_config(controller):
    """重新加载配置"""
    try:
        success = controller.config_manager.reload_config()
        
        if success:
            return server.successed('配置已重新加载')
        else:
            return server.failed('重新加载配置失败')
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'重新加载配置失败: {str(e)}')

@server.app.route('/api/factory-test/retest', methods=['POST', 'OPTIONS'], endpoint='factory_test_retest')
@require_factory_test
def retest_tests(controller):
    """复测指定测试"""
    try:
        result = controller.retest_tests()
        
        if result['success']:
            return server.successed(result['message'])
        else:
            return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'复测准备失败: {str(e)}')

@server.app.route('/api/factory-test/auto-start', methods=['POST', 'OPTIONS'], endpoint='factory_test_auto_start')
@require_factory_test
def start_auto_test(controller):
    """启动一键启动模式"""
    try:
        result = controller.start_auto_test_mode()
        
        if result['success']:
            return server.successed(body={'data': result})
        else:
            return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'启动一键测试失败: {str(e)}')

@server.app.route('/api/factory-test/auto-stop', methods=['POST', 'OPTIONS'], endpoint='factory_test_auto_stop')
@require_factory_test
def stop_auto_test(controller):
    """停止一键启动模式"""
    try:
        result = controller.stop_auto_test_mode()
        
        if result['success']:
            return server.successed(result['message'])
        else:
            return server.failed(result['message'])
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'停止一键测试失败: {str(e)}')

@server.app.route('/api/factory-test/auto-next', methods=['POST', 'OPTIONS'], endpoint='factory_test_auto_next')
@require_factory_test
def auto_next_test(controller):
    """一键启动模式：获取下一个待启动的测试"""
    try:
        body = request.get_json(silent=True) or {}
        completed_index = body.get('completed_index', -1)
        
        if completed_index < 0:
            return server.failed('completed_index 无效')
        
        result = controller.get_auto_next_test(completed_index)
        
        if result['success']:
            return server.successed(body={'data': result})
        else:
            return server.failed(result.get('message', '获取下一个测试失败'))
    
    except Exception as e:
        logging.exception(e)
        return server.failed(f'获取下一个测试失败: {str(e)}')

@server.app.route('/api/factory-test/export', methods=['GET', 'OPTIONS'], endpoint='factory_test_export')
@require_factory_test
def export_data(controller):
    """导出测试数据为zip文件"""
    try:
        buffer, filename = controller.export_data()
        
        # URL编码文件名，确保特殊字符正确处理
        encoded_filename = quote(filename)
        
        return server.response(buffer, {
            "Content-Type": "application/zip",
            "Content-Disposition": f"attachment; filename=\"{filename}\"; filename*=UTF-8''{encoded_filename}",
            "Content-Length": str(buffer.getbuffer().nbytes),
            "Access-Control-Expose-Headers": "Content-Disposition"
        })
    
    except FileNotFoundError as e:
        logging.error(f"[FactoryTest API] 导出数据失败: {e}")
        return server.failed(f'导出数据失败: {str(e)}', status=404)
    except Exception as e:
        logging.exception(e)
        return server.failed(f'导出数据失败: {str(e)}', status=500)

@server.app.route('/api/factory-test/events', methods=['GET', 'OPTIONS'], endpoint='factory_test_events')
@require_factory_test
def factory_test_events(controller):
    """SSE：推送测试状态和日志"""
    try:
        logging.info("[FactoryTest SSE] 客户端尝试连接")
        
        def event_stream():
            """事件流生成器"""
            last_log_count = 0
            last_status_json = None
            last_heartbeat = time.time()
            
            try:
                logging.info("[FactoryTest SSE] 事件流开始")
                
                # 立即发送一个初始事件
                initial_payload = {
                    'type': 'connected',
                    'timestamp': time.time()
                }
                yield f"event: connected\ndata: {json.dumps(initial_payload, ensure_ascii=False)}\n\n"
                
                while True:
                    # 1. 检查状态变化
                    try:
                        status_result = controller.get_test_status()
                        if status_result['success']:
                            current_status_json = json.dumps({
                                'tests': status_result['tests'],
                                'can_retest': status_result.get('can_retest', False),
                                'can_start_test_names': status_result.get('can_start_test_names', [])
                            }, sort_keys=True)
                            
                            # 状态有变化时推送
                            if current_status_json != last_status_json:
                                payload = {
                                    'type': 'status',
                                    'data': {
                                        'tests': status_result['tests'],
                                        'can_retest': status_result.get('can_retest', False),
                                        'can_start_test_names': status_result.get('can_start_test_names', [])
                                    },
                                    'timestamp': time.time()
                                }
                                yield f"event: status\ndata: {json.dumps(payload, ensure_ascii=False)}\n\n"
                                last_status_json = current_status_json
                                last_heartbeat = time.time()
                    except Exception as e:
                        logging.error(f"[FactoryTest SSE] 获取状态失败: {e}")
                    
                    # 2. 推送新日志（使用增量获取）
                    try:
                        # 使用 start_index 获取新产生的日志
                        logs_result = controller.get_logs(limit=1000, filtered=True, start_index=last_log_count)
                        if logs_result['success']:
                            new_logs = logs_result['logs']
                            total_logs = logs_result.get('total', last_log_count + len(new_logs))
                            
                            if new_logs:
                                logging.info(f"[FactoryTest SSE] 推送 {len(new_logs)} 条新日志 (start_index={last_log_count})")
                                for i, log in enumerate(new_logs):
                                    try:
                                        payload = {
                                            'type': 'log',
                                            'data': log,
                                            'timestamp': time.time()
                                        }
                                        yield f"event: log\ndata: {json.dumps(payload, ensure_ascii=False)}\n\n"
                                    except Exception as e:
                                        logging.warning(f"[FactoryTest SSE] 推送单条日志失败 (idx={i}), 跳过: {e}")
                                
                                # 更新计数器
                                last_log_count += len(new_logs)
                                last_heartbeat = time.time()
                            
                            # 处理日志被清空的情况（总数变小）
                            if total_logs < last_log_count:
                                last_log_count = total_logs
                    except Exception as e:
                        logging.error(f"[FactoryTest SSE] 获取日志失败: {e}")
                    
                    # 3. 心跳包（每 10 秒）
                    if time.time() - last_heartbeat > 10:
                        heartbeat_payload = {
                            'type': 'heartbeat',
                            'timestamp': time.time()
                        }
                        yield f"event: heartbeat\ndata: {json.dumps(heartbeat_payload, ensure_ascii=False)}\n\n"
                        last_heartbeat = time.time()
                    
                    # 短暂休眠，避免 CPU 占用过高
                    time.sleep(0.1)
            
            except GeneratorExit:
                logging.info("[FactoryTest SSE] 客户端断开连接")
                return
            except Exception as e:
                logging.error(f"[FactoryTest SSE] 事件流异常: {e}")
                logging.exception(e)
                return
        
        response = Response(stream_with_context(event_stream()), mimetype='text/event-stream')
        response.headers['Cache-Control'] = 'no-cache'
        response.headers['Connection'] = 'keep-alive'
        response.headers['X-Accel-Buffering'] = 'no'
        response.headers['Access-Control-Allow-Origin'] = '*'
        response.headers['Access-Control-Allow-Methods'] = 'GET, OPTIONS'
        response.headers['Access-Control-Allow-Headers'] = 'Content-Type, Authorization'
        
        logging.info("[FactoryTest SSE] 响应已创建")
        return response
    
    except Exception as e:
        logging.error(f"[FactoryTest SSE] 创建事件流失败: {e}")
        logging.exception(e)
        return server.failed(f'创建事件流失败: {str(e)}')

# ==========================================
# 初始化
# ==========================================
logging.info("[FactoryTest API] 工厂测试 API 已加载")

