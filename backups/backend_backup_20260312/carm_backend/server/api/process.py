import server
from basic.process import PROCESS_MAP

@server.app.route('/api/process/switch', methods=['POST', 'OPTIONS'])
def switchProcess():
    try:
        if server.request.method != 'POST':
           return server.successed()

        body = server.request.get_json()
        process: str = body['process']
        open: bool = body['open']

        if process not in PROCESS_MAP:
            return server.failed('非法程序')
        if "switch" not in PROCESS_MAP[process]:
            return server.failed('程序不支持启动/停止')

        data = body.get('data', {})
        result = PROCESS_MAP[process]["switch"](open, data)
        print('{} {} with data {}, ret = {}'.format(open, process, data, result))

        if result is False:
           return server.failed(f'程序{"启动" if open else "停止"}失败')
        return server.successed()
    except Exception as e:
        print(e)
        return server.failed()

@server.app.route('/api/process/active', methods=['GET'])
def activateProcess():
    try:
        process: str = server.request.args.get('process', '')

        if process not in PROCESS_MAP:
           return server.failed('非法程序')
        if "active" not in PROCESS_MAP[process]:
           return server.failed('程序不支持查询状态')

        result = PROCESS_MAP[process]["active"]()
        return server.successed(body={"active": result})
    except Exception as e:
        print(e)
        return server.failed()
