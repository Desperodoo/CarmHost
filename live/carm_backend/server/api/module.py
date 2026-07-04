import server
import os
import shutil

import pybullet as p
import pybullet_data
import base64
import cv2
import time
import numpy as np
from io import BytesIO
import threading
import random

# 连接物理引擎
p.connect(p.DIRECT)
# p.connect(p.GUI)
# 不展示 GUI 套件
p.configureDebugVisualizer(p.COV_ENABLE_GUI, 0)
# 添加资源路径
p.setAdditionalSearchPath(pybullet_data.getDataPath())
# 加载机器人资源
path = '/home/wang/carm_frontend/src/carm_teach_pendant/public/robot_modules/xarm/urdf/xarm.urdf'
robot = p.loadURDF(path, useFixedBase=True)

# 设置重力
# p.setGravity(0, 0, -9.8)

width = 480
height = 720

fov = 60 # 视角
aspect = width / height # 长宽比
near = 0.02 # 最近拍摄距离
far = 20   # 最远拍摄距离

    
cameraPos = [1.5, -1.5, 1.5]  # 相机位置
targetPos = [0, 0, 0.5]   # 目标位置
cameraUpPos = [0, 0, 1] # 相机朝上的位置

robotJoints = [0, 0, 0, 0, 0, 0, 0]
delta = 0.2

# 计算视角矩阵
viewMartrix = p.computeViewMatrix(cameraPos, targetPos, cameraUpPos, 0)

# 计算投影矩阵
projectionMatrix = p.computeProjectionMatrixFOV(fov, aspect, near, far)

@server.app.route('/api/module/render', methods=['GET'])
def moduleRender():
   try:
        joints = server.request.get_json()['joints']
        print(joints)
        return server.send_file(robotRenderToPng(joints), mimetype='image/png')
   except Exception as e:
      print(e)
      return server.failed()

server.app.config['SECRET_KEY'] = 'SECRET_KEY'
# 创建 SocketIO 实例并赋值给 server 模块
socketio = server.SocketIO(server.app)

def robotRenderToPng(joints, png = False):
    for i in range(6):
        p.resetJointState(robot, i, joints[i])

    # 获取渲染后的图片
    w, h, result, depth, seg = p.getCameraImage(width, height, viewMartrix, projectionMatrix, renderer=p.ER_BULLET_HARDWARE_OPENGL)
    # 将图片转换为 OpenCV 格式
    rgbImg = cv2.cvtColor(result, cv2.COLOR_RGB2BGR)
    suc, pngImg = cv2.imencode('.png', rgbImg)
    print(suc)
    if suc:
        if png:
            return pngImg
        buffer = BytesIO()
        buffer.write(pngImg.tobytes())
        buffer.seek(0)
        return buffer
    else:
        raise Exception('failed to encode image')

@server.app.before_request
def before_request():
    print('before_request')
    # if server.request.environ.get('HTTP_CONNECTION') == 'keep-alive':
    #     response = server.Response()
    #     response.headers['Connection'] = 'keep-alive'
    #     response.headers['Keep-Alive'] = 'timeout=5, max=1000'
    #     print(response)
    #     return response

@server.app.after_request
def after_request(response):
    print('after_request')
    print(response.headers)
    print(server.request.url_rule)
    url = server.request.url_rule.rule
    if url.endswith('stream'):
        # response.headers['Connection'] = 'keep-alive'
        # response.headers['Keep-Alive'] = 'timeout=5, max=1000'
        if response.headers.get('Keep-Alive') == 'false':
            socketio.disconnect()
    return response


def sendImageStream():
    while True:
        joints1 = [0,0,0,0,0,0]
        joints2 = [1,1,1,1,1,1]
        if random.random() % 2 == 0:
            base64Img = base64.b64encode(robotRenderToPng(joints1, True)).decode('utf-8')
        else:
            base64Img = base64.b64encode(robotRenderToPng(joints2, True)).decode('utf-8')
        socketio.emit('image', base64Img)
        if not server.request.environ.get('HTTP_KEEP_ALIVE'):
            break
    pass

@server.app.route('/api/module/stream', methods=['GET'])
def moduleRenderStream():
   try:
        thd = threading.Thread(target=sendImageStream)
        thd.daemon = True
        thd.start()
        return ''

   except Exception as e:
      print(e)
      return server.failed()

