import server
import json
import os
import zipfile
import shutil
from basic.logFile import get_log_info, download_log_file

@server.app.route('/api/logFile/list', methods=['GET'])
def getLogFile():
    try:
        file_info_list = get_log_info()
        return server.successed(body={'data': file_info_list})
    except Exception as e:
        print(e)
        return server.failed('获取时出现失败', -1)

@server.app.route('/api/logFile/download', methods=['GET'])   
def downloadLogFile():
    try:
        file = server.request.args.get('file')

        result = download_log_file(file)
        if result[0] == -1:
            print('download failed:', result[1])
            return server.failed('打包日志失败', -1)
        print('download file:', result[1])
        rsp = server.send_file(result[1], mimetype='application/zip',  as_attachment=True, download_name='logs.zip')
        rsp.headers['Access-Control-Allow-Origin'] = '*'
        rsp.headers['Access-Control-Allow-Methods'] = '*'
        rsp.headers['Access-Control-Allow-Headers'] = '*'
        return rsp
    except Exception as e:
        print(e)
        return server.failed('下载时出现失败', -1)

@server.app.route('/api/logFile/read', methods=['GET'])
def readLogFile():
    try:
        file = server.request.args.get('file')
        if file is None:
            print('file is None')
            return server.failed('请求为空', -1)
        # 解析 JSON 字符串
        parsed_data = json.loads(file)

        # 定义保存文件和目录
        tar_dir = server.controllerLogDir
        if parsed_data['type'] == 'info':
            tar_dir = os.path.join(tar_dir, 'logs')
            tar_dir = os.path.join(tar_dir, parsed_data['date'])
        else:
            tar_dir = os.path.join(tar_dir, 'errlogs')
        tar_dir = os.path.join(tar_dir, parsed_data['file'])
        if not os.path.exists(tar_dir):
            print('file not exists', tar_dir)
            return server.failed('文件不存在', -1)
        return server.send_file(tar_dir, as_attachment=True, download_name=parsed_data['file'], mimetype='text/plain')
    except Exception as e:
        print(e)
        return server.failed('读取时出现失败', -1)