import zipfile
import io
import os

def compressFile(path: str, writeFile: bool) -> io.BytesIO:
    """
        return: compressed file name if writeFile is true, else return buffer
    """
    if not os.path.exists(path):
        raise FileNotFoundError("file does not exist")
    
    fileName = os.path.basename(path)
    buffer = io.BytesIO()
        
    with zipfile.ZipFile(buffer, 'w', zipfile.ZIP_DEFLATED) as zipf:
        if os.path.isfile(path):
            zipf.write(path, fileName)
        else:
            # 压缩目录及其子目录
            for root, dirs, files in os.walk(path):
                for file in files:
                    file_path = os.path.join(root, file)
                    # 计算在ZIP文件中的相对路径
                    arcname = os.path.relpath(file_path, os.path.dirname(path))
                    zipf.write(file_path, arcname)
                    print(f"已添加文件: {file_path}")
    buffer.seek(0)
    if writeFile:
        with open(fileName + ".zip", "wb") as zipFile:
            zipFile.write(buffer.getvalue())
    return buffer

def extractFile(path: str, dest: str):
    # 打开ZIP文件
    with zipfile.ZipFile(path, 'r') as zip_ref:
        # 解压文件到指定目录
        zip_ref.extractall(dest)

if __name__ == "__main__":
    zipName = compressFile(os.getcwd() + "/../api")
    extractFile(zipName, "./test")