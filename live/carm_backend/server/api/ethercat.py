import server
from basic.ethercat import dumpsSlaves, dumpsCstruct, getSupportMode, setSlaveAlias, getRtuXmlInfo, getServoXmlInfo

@server.app.route('/api/ethercat/slaves', methods=['GET'])
def getEthercatSlaves():
   try:
      #? for debug
      # with open('server/basic/slaves', 'r') as f:
      #    output = f.read()
      #    matches:list = dumpsSlaves(output)
      #? for debug
      matches:list = dumpsSlaves()
      return server.successed(body={'data': matches})
   except Exception as e:
      print(e)
      return server.failed('获取时出现失败', -1)

@server.app.route('/api/ethercat/structure', methods=['GET'])
def getEthercatStructure():
   try:
      #? for debug
      # with open('server/basic/cstruct', 'r') as f:
      #    output = f.read()
      #    struct = dumpsCstruct(output)
      #? for debug
      struct = dumpsCstruct()
      return server.successed(body={'data': struct})
   except Exception as e:
      print(e)
      return server.failed('获取时出现失败', -1)
   
@server.app.route('/api/ethercat/support_mode', methods=['GET'])
def getEthercatSupportMode():
   try:
      master = server.request.args.get('master')
      position = server.request.args.get('position')
      print('get support mode, master:', master, 'position:', position)
      mode = getSupportMode(master=master, position=position)
      if mode == -1:
         return server.failed('获取支持模式失败', -1)
      return server.successed(body={'data': mode})
   except Exception as e:
      print(e)
      return server.failed('获取时出现失败', -1)
   
@server.app.route('/api/ethercat/alias', methods=['POST', 'OPTIONS'])
def setEthercatSlaveAlias():
   try:
      if server.request.method == 'OPTIONS':
         return server.successed()

      req:dict = server.request.get_json()
      master_id = req['master_id']
      ring_pos = req['ring_position']
      alias = req['alias']

      print('get support mode, master_id:', master_id, ' ring_pos:', ring_pos, 'alias:', alias)

      if not setSlaveAlias(master_id, ring_pos, alias):
         return server.failed('设置别名失败', -1)
      return server.successed()
   except Exception as e:
      print(e)
      return server.failed('设置别名时出现异常', -1)
   
@server.app.route('/api/ethercat/xml', methods=["GET"])
def getEthercatXmlInfo():
   try:
      master_id = server.request.args.get('master_id')
      rin_pos = server.request.args.get('ring_position')
      path = server.request.args.get("path")
      slaveType = server.request.args.get("type")
      print('getEthercatXmlInfo, master:', master_id, 'position:', rin_pos, "path", path, 'slaveType', slaveType)

      path = server.moduleAbsPath["motor"] + path
      if slaveType == 'rtu':
         xmlInfo: dict = getRtuXmlInfo(path, master_id, rin_pos)
         if not ("rtu_driver" in xmlInfo and "rtu_device" in xmlInfo and "rtu" in xmlInfo):
            return server.failed("所选文件无法将指定从站解析为 RTU 设备", -2)
      else:
         xmlInfo: dict = getServoXmlInfo(path, master_id, rin_pos)
         if "servo_driver" not in xmlInfo:
            return server.failed("所选文件无法将指定从站解析为 Servo 设备", -2)

      print('xml info: ', xmlInfo)
      return server.successed(body={'data': xmlInfo})
   except Exception as e:
      print(e)
      return server.failed(str(e), -1)