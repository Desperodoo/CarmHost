import server
import os
import json
import time
import zipfile
import io
import shutil
import logging


#* 加载配置文件
@server.app.route('/api/config/load', methods=['GET'])
def configLoad():
    """
        url: GET /config/load?path=basics_config.json&default=true&module=controller HTTP/1.1
        body: none
    """
    try:
        path = server.request.args.get('path')
        module = server.request.args.get('module')

        modulePath = server.moduleAbsPath.get(module)
        if modulePath is None:
            return server.failed('unkown module ' + module)
        else: 
            path = modulePath + path
        print('path: ', path)
        print('module: ', module, modulePath)

        if not os.path.isfile(path):
            return server.failed('file is not a regular file or does not exist')
        
        #* 是否为备份(默认)文件
        isDefault = server.request.args.get('default', False) # 获取位于 URL 中的动态参数
        if type(isDefault) is str:
            isDefault = isDefault != '0'

        #* 备份文件路径
        customizePath = path + server.suffix
        print('customizePath: ', customizePath)
        
        if isDefault and os.path.exists(customizePath):
            print('find backup config file: ', customizePath)
            path = customizePath

        return server.sendJsonFile(path)
    except Exception as e:
        logging.exception(e)
        return server.failed()


#* 写入配置文件，不存在则新建
@server.app.route('/api/config/write', methods=['POST', 'OPTIONS'])
def configWrite():
    """
        url: config/write
        body: {
            module: 'controller'
            path: 'basic_config.json'
            data: {}
        }
    """
    try:
        if server.request.method == 'OPTIONS':
            return server.successed()
        body:dict = server.request.get_json()
        module = body['module']
        path = body['path']
        data = body['data']
        print(body)

        modulePath = server.moduleAbsPath.get(module)
        if modulePath is None:
            return server.failed('unkown module ' + module)
        else: 
            path = modulePath + path
        
        #* 父目录不存在则创建
        if not os.path.exists(os.path.dirname(path)):
            os.makedirs(os.path.dirname(path))

        if os.path.exists(path) and not os.path.isfile(path):
            return server.failed('file exists and it is not a regular file')

        with open(path, 'w+') as f:
           f.write(data if not path.endswith('.json') else json.dumps(data, ensure_ascii=False, indent=4)) #* convert python object to json string
           f.write('\n') #* add a new line
        return server.successed()
    except Exception as e:
        logging.exception(e)
        return server.failed()

#* 判断文件是否存在
@server.app.route('/api/config/exist', methods=['GET'])
def configExist():
    """
        url: GET /config/exist?path=basics_config.json&module=controller HTTP/1.1
        body: none
    """
    try:
        path = server.request.args.get('path')
        module = server.request.args.get('module')

        modulePath = server.moduleAbsPath.get(module)
        if modulePath is None:
            return server.failed('unkown module ' + module)
        else: 
            path = modulePath + path

        if os.path.exists(path):
            return server.successed()
        else:
            return server.failed()
    except Exception as e:
        logging.exception(e)
        return server.failed()

#* 导入并解压配置文件，包含 motor_contorl 和 controller，类型为 zip 压缩包
@server.app.route('/api/config/import', methods=['POST', 'OPTIONS'])
def configImport():
    """
        url: POST /config/import HTTP/1.1
        body: file_content
    """
    try:
        if server.request.method != 'POST':
           return server.successed()
        file = server.request.files.get('file') 
        if file is None:
           return server.failed('no file part', -1) 
        # /var/www/backend/uploadFiles/XXX
        path = 'uploadFiles/' + file.filename
        file.save(path)

        with zipfile.ZipFile(path, 'r') as zip_ref:
            # 遍历ZIP中的所有文件
            for member in zip_ref.namelist():
                print("-------------------------------------")
                print("member: ", member)
                save_path = None
                if member.find("motor") != -1:
                    save_path = server.moduleAbsPath.get("motor") + "config/"
                elif member.find("controller") != -1:
                    save_path = server.moduleAbsPath.get("controller") + "config/"
                else:
                    continue
                abspath = member.split("/", 2)[-1] # 获取配置文件相对路径，如 scenario/scenario.json
                filename = os.path.basename(abspath) # 获取文件名

                # 跳过目录
                if not filename:
                    continue
                save_path = save_path + abspath # 绝对路径
                print("abspath: ", abspath)
                print("filename: ", filename)
                print("save_path: ", save_path)

                # 确保目标目录存在
                os.makedirs(os.path.dirname(save_path), exist_ok=True)

                # 提取文件到目标路径
                source = zip_ref.open(member)
                target = open(save_path, 'wb')

                with source, target:
                    target.write(source.read())

        return server.successed()
    except Exception as e:
        logging.exception(e)
        return server.failed("导入失败", -1)
    
#* 导出配置文件为 zip，包含 motor_contorl 和 controller
@server.app.route('/api/config/export', methods=['GET'])
def configExport():
    """
        url: GET /config/export HTTP/1.1
        body: none
    """
    try:
        print("-------------------------------------")
        #* 创建临时文件夹
        now = int(round(time.time() * 1000))
        timestamped = time.strftime('%Y%m%d', time.localtime(now / 1000))
        name = "gmc_config_" + timestamped
        print(name)
        if os.path.exists(name):
            shutil.rmtree(name)
        os.makedirs(name)
        
        #* 拷贝配置文件
        controllerPath = server.moduleAbsPath.get('controller')
        motorPath = server.moduleAbsPath.get('motor')
        print(controllerPath, motorPath)
        if not os.path.exists(controllerPath) or not os.path.exists(motorPath):
            return server.failed("配置文件源目录不存在", status=404) # not found

        shutil.copytree(controllerPath + "config/", name + "/controller")
        shutil.copytree(motorPath + "config/", name + "/motor")

        if os.path.exists(name + "/motor/xml"):
            shutil.rmtree(name + "/motor/xml")

        # #TD compress and send file
        # 创建内存中的ZIP文件对象
        buffer = io.BytesIO()
        with zipfile.ZipFile(buffer, 'w', zipfile.ZIP_DEFLATED) as zipf:
            # 压缩目录及其子目录
            for root, dirs, files in os.walk(name):
                for file in files:
                    file_path = os.path.join(root, file)
                    if not file_path.endswith(".json"):
                        continue
                    # 计算在ZIP文件中的相对路径
                    arcname = os.path.relpath(file_path, os.path.dirname(name))
                    zipf.write(file_path, arcname)
                    print(f"已添加文件: {file_path}")

        buffer.seek(0)
        shutil.rmtree(name)
        return server.response(buffer, {
            "Content-Type": "application/zip",
            "Content-Disposition": f"attachment; filename={name}.zip",
            "Content-Length": buffer.getbuffer().nbytes,
            'Access-Control-Expose-Headers': 'Content-Disposition'
        })
    except Exception as e:
        logging.exception(e)
        return server.failed("导出失败", -1, status=500) # internal error