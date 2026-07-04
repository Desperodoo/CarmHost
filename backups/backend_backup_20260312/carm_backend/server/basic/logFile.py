import os
import server
import json
import zipfile
import shutil
from datetime import datetime

def datetime_handler(x):
    if isinstance(x, datetime):
        return x.isoformat()
    raise TypeError("Unknown type")

def get_file_info(folder, file_info_list=[]):
    
    dir_base_name = os.path.basename(folder)
    list = {
        'date': dir_base_name,
        'timestamp': datetime.fromtimestamp(os.stat(folder).st_mtime).strftime('%Y-%m-%d %H:%M:%S'),
        'files': []
    }
    for entry in os.scandir(folder):
        if entry.is_file():
            file_info = {
                'name': os.path.basename(entry.path),
                'size': entry.stat().st_size / 1024,
                'timestamp': datetime.fromtimestamp(entry.stat().st_mtime).strftime('%Y-%m-%d %H:%M:%S')
            }
            list['files'].append(file_info)
        elif entry.is_dir():
            get_file_info(entry.path, file_info_list)
    if len(list['files']) > 0:
        list['files'].sort(
            key=lambda x: datetime.strptime(x['timestamp'], '%Y-%m-%d %H:%M:%S'), 
            reverse=True
        )
        file_info_list.append(list)
    # 对file_info_list按timestamp排序
    file_info_list.sort(
        key=lambda x: datetime.strptime(x['timestamp'], '%Y-%m-%d %H:%M:%S'), 
        reverse=True
    )
    return file_info_list

def get_log_info(file_info_list={}):
    log_path = f"{server.controllerLogDir}/logs/"
    err_path = f"{server.controllerLogDir}/errlogs/"
    print(f"log folder: {log_path}")
    print(f"err folder: {err_path}")
    info_list = []
    get_file_info(log_path, info_list)
    err_list = []
    get_file_info(err_path, err_list)
    file_info_list['log'] = info_list
    file_info_list['err'] = err_list
    
    return file_info_list

def download_log_file(file) -> tuple:
    try:
        if file is None:
            return -1, '文件名为空'
        # 解析 JSON 字符串
        # 解析 JSON 字符串
        parsed_data = json.loads(file)

        # 定义保存文件和目录
        output_dir = server.controllerLogDir
        logs_dir = os.path.join(output_dir, 'logs')
        err_dir = os.path.join(output_dir, 'errlogs')
        target_dir = os.path.join(output_dir, 'tmp')
        target_log = os.path.join(target_dir, 'logs')
        target_err = os.path.join(target_dir, 'errlogs')

        # 创建文件夹
        os.makedirs(target_dir, exist_ok=True)
        os.makedirs(target_log, exist_ok=True)
        os.makedirs(target_err, exist_ok=True)

        # 创建文件夹和文件
        for folder, entries in parsed_data.items():
            base_path = logs_dir if folder == 'log' else err_dir

            for entry in entries:
                if entry['date'] and folder == 'log':
                    date_folder = os.path.join(base_path, entry['date'])
                    log_target = os.path.join(target_log, entry['date'])
                    os.makedirs(log_target, exist_ok=True)
                else:
                    date_folder = base_path

                files = entry['files']
                for file in files:
                    file_name = file['name']
                    file_path = os.path.join(date_folder, f"{file_name}")
                    print(f"Copying {file_path} to {log_target if folder == 'log' else target_err}")
                    shutil.copy(file_path, log_target if folder == 'log' else target_err)
                    # with open(file_path, 'w') as f:
                    #     f.write(f"This is file {file_name} from date {entry['date']}")

        print(f"Files created in {output_dir}")

        zip_file_path = os.path.join(output_dir, 'log.zip')
        # 创建 zip 文件
        with zipfile.ZipFile(zip_file_path, 'w', zipfile.ZIP_DEFLATED) as zipf:
            for root, _, files in os.walk(target_dir):
                for file in files:
                    file_path = os.path.join(root, file)
                    arcname = os.path.relpath(file_path, target_dir)
                    zipf.write(file_path, arcname)

        # 清理临时文件夹
        shutil.rmtree(target_dir)

        print(f"Created zip file at: {zip_file_path}")
        return 1, zip_file_path
    except Exception as e:
        print(e)
        return -1, '下载时出现失败'

# file_info_list = get_log_info()

# print('log files:')
# print('-----------------------------')
# for info in file_info_list['log']:
#     print(f"Date: {info['date']}")
#     for file in info['files']:
#         print(f"name: {info['date']}/{file['name']}")
#         print(f"Size: {file['size']} bytes")
#         print(f"Timestamp: {file['timestamp']}")
#         print('-----------------------------')
# print('err files:')
# for info in file_info_list['err']:
#     print(f"Date: {info['date']}")
#     for file in info['files']:
#         print(f"name: {info['date']}/{file['name']}")
#         print(f"Size: {file['size']} bytes")
#         print(f"Timestamp: {file['timestamp']}")
#         print('-----------------------------')
