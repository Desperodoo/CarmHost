from flask import Flask, request, Response, send_file

import json
import os
import re

def response(body, headers:dict={}, status:int=200):
    if isinstance(body, dict):
        rsp = Response(json.dumps(body, ensure_ascii=False))
    else :
        rsp = Response(body)
    rsp.status = status
    rsp.headers['Access-Control-Allow-Origin'] = '*'
    rsp.headers['Access-Control-Allow-Methods'] = '*'
    rsp.headers['Access-Control-Allow-Headers'] = '*'
    # rsp.headers['Connection'] = 'Close'

    for key, value in headers.items():
        rsp.headers[key] = value

    return rsp

def successed(msg='successed', code=1, *, status:int=200, body:dict={}, headers:dict={}):
    body['msg'] = msg
    body['code'] = code
    headers['Content-Type'] = 'application/json'
    return response(body, headers, status)

def failed(msg='failed', code=0, *, status:int=200, body:dict={}, headers:dict={}):
    return successed(msg, code, status=status, body=body, headers=headers)

def handleEnvVariable(val: str) ->  str:
    env_vars = re.findall(r'\${(.*?)}', val)
    for var in env_vars:
        value = os.environ.get(var)
        if value is None:
            raise Exception('cannot find enviroment variable: {}'.format(var))
        else:
            val = val.replace(f'${{{var}}}', value)
    return val

def eraseJsonComment(json_str: str) -> str:
    content = re.sub(r'//.*$', '', json_str, flags=re.MULTILINE)  # 删除行末注释
    content = re.sub(r'^[ \t]+', '', content, flags=re.MULTILINE) # 删除行首缩进
    content = re.sub(r'\n+', '', content)                         # 删除多余换行
    return content.strip()

def sendJsonFile(path: str, headers: dict = {})->str:
    with open(path, 'r') as f:
        content = f.read()

    headers['Content-Type'] = 'application/json'
    return response(eraseJsonComment(content), headers)

def sendImgFile(path: str, headers: dict = {})->str:
    with open(path, 'br') as f:
        content = f.read()

    # headers['Access-Control-Allow-Origin'] = '*'
    # headers['Accept'] = 'image/avif,image/webp,image/apng,image/svg+xml,image/*,*/*;q=0.8'
    # headers['Accept-Encoding'] = 'gzip, deflate, br, zstd'
    # headers['Content-Type'] = 'image/*,*/*'
    return response(content, headers)


#* 创建全局 flask app
app = Flask(__name__)

#* 工作路径
workDir = '/var/www/backend/'

#* 配置文件的备份的后缀
suffix = '.default'

#* 工控机控制器安装路径
moduleAbsPath :dict = {
    'controller': '/usr/local/bin/carm_ws_ros2/install/arm_control/',
    'motor': '/usr/local/bin/carm_ws_ros2/install/motor_control/',
    'process': '/var/www/backend/params/processConfig/'
}

controllerLogDir="/usr/local/bin/carm_ws_ros2/carm_log/arm_control/"

if __name__ == '__main__':
    path = '/home/wang/carm_ws_ros2/install/carm_controller/config/basics_config.json'
    with open(path,'r') as f:
        print(eraseJsonComment(f.read()))
