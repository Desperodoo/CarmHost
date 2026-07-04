import server
import os
import shutil
import logging
from basic.file import compressFile, extractFile

# 加载文件
@server.app.route('/api/file/load', methods=['GET'])
def fileLoad():
   try:
      path = server.request.args.get('path', '') # 获取位于 URL 中的动态参数
      path = server.handleEnvVariable(path)
      isJson = path.endswith('.json') 
      print(path, isJson)

      if not os.path.exists(path) or not os.path.isfile(path):
         return server.failed('file does not exists or is not a regular file')

      if isJson:
         return server.sendJsonFile(path)
      else:
         with open(path, 'r') as f:
            content = f.read()
         return content
   except Exception as e:
      logging.exception(e)
      return server.failed()
   
# 递归获取文件列表
@server.app.route('/api/file/list', methods=['GET'])
def fileList():
   try:
      path = server.request.args.get('path', '')
      path = server.handleEnvVariable(path)

      module = server.request.args.get('module', '')
      if module != '' and server.moduleAbsPath.get(module) != None:
         path = server.moduleAbsPath[module] + path
         
      print(path)

      if not os.path.exists(path) or os.path.isfile(path):
         return server.failed('folder does not exists or it is a regular file')
      
      def getFileList(path):
         fileInfo = list()
         files = os.listdir(path)
         for file in files:
            relativePath = path + '/' + file
            if os.path.isdir(relativePath):
               info = {'label': file, 'type': 'folder', 'children': getFileList(relativePath)}
            else:
               info = {'label': file, 'type': 'file'}
            fileInfo.append(info)
         
         fileInfo.sort(key=lambda x: x['type']=='file')
         return fileInfo

      return server.successed(body={'list':getFileList(path)})
   except Exception as e:
      logging.exception(e)
      return server.failed()

# 删除
@server.app.route('/api/file/delete', methods=['POST', 'OPTIONS'])
def fileDelete():
   try:
      body = server.request.get_json()
      path = server.handleEnvVariable(body['path'])
      fileType = body['type']
      print(body, path, fileType)

      if not os.path.exists(path):
         return server.failed('file does not exists')
      
      if fileType == 'file':
         os.remove(path)
      elif fileType == 'folder':
         shutil.rmtree(path)
   except Exception as e:
      logging.exception(e)
      return server.failed()
   return server.successed()

# 重命名
@server.app.route('/api/file/rename', methods=['POST', 'OPTIONS'])
def fileRename():
   try:
      body = server.request.get_json()
      path = server.handleEnvVariable(body['path'])
      print(body, path)

      if not os.path.exists(path):
         return server.failed('file does not exists')
      absPath = server.workDir + path # 文件的绝对路径
      newName = os.path.dirname(absPath) + '/' + body['newName'] # 文件的父目录

      print(absPath, '\n', newName)
      os.rename(absPath, newName)
   except Exception as e:
      logging.exception(e)
      return server.failed()
   return server.successed()

# 新建空文件
@server.app.route('/api/file/new', methods=['POST', 'OPTIONS'])
def fileNew():
   try:
      body = server.request.get_json()
      path = server.handleEnvVariable(body['path'])
      fileType = body['type']
      print(body, path, fileType)

      if os.path.exists(path):
         return server.failed('file exists')
      
      if fileType == 'file':
         with open(path, 'w') as f:
            f.write('')
      elif fileType == 'folder':
         os.makedirs(path)
      return server.successed()
   except Exception as e:
      logging.exception(e)
      return server.failed()

# 写入已存在的文本文件
@server.app.route('/api/file/write', methods=['POST', 'OPTIONS'])
def fileWrite():
   try:
      body: dict = server.request.get_json()
      path = server.handleEnvVariable(body['path'])
      data = body['data']
      print('body:', body)

      dir_name = os.path.dirname(path)
      if not os.path.exists(dir_name):
         os.makedirs(dir_name)
      with open(path, 'w') as f:
         f.write(str(data))
      return server.successed()
   except Exception as e:
      logging.exception(e)
      return server.failed()

# 上传文件
@server.app.route('/api/file/upload', methods=['POST', 'OPTIONS'])
def fileUpload():
   try:
      if server.request.method != 'POST':
         return server.successed()
      file = server.request.files.get('file')

      # /var/www/backend/uploadFiles/xxx
      path = 'uploadFiles/' + file.filename
      print(path)

      if file is None:
         return server.failed('no file part', -1)

      # file exists, rename old file, and save new
      if os.path.exists(path):
         os.rename(path, path+'.bk')
         print('file exists, rename old file, and save new')

      file.save(path)
      return server.successed()
   except Exception as e:
      logging.exception(e)
      return server.failed(code=0)

# 打包与上传文件
@server.app.route('/api/file/export', methods=['GET'])
def fileExport():
   try:
      path = server.request.args.get('path', '')
      fileName = os.path.basename(path)
      buffer = compressFile(path, False)
      return server.response(buffer, {
          "Content-Type": "application/zip",
          "Content-Disposition": f"attachment; filename={fileName}.zip",
          "Content-Length": buffer.getbuffer().nbytes
      })
   except Exception as e:
      logging.exception(e)
      return server.failed(code=0)

# 导入与解压文件
@server.app.route('/api/file/import', methods=['POST', "OPTION"])
def fileImport():
   try:
      if server.request.method != 'POST':
         return server.successed()
      file = server.request.files.get('file')
      dest = server.request.form.get("dest")
      path = 'uploadFiles/' + file.filename  # /var/www/backend/uploadFiles/xxx
      print("path: ", path)
      print("dest: ", dest)

      file.save(path)
      extractFile(path, dest)
      return server.successed()
   except Exception as e:
      logging.exception(e)
      return server.failed(code=0)