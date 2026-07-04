import server
import os
import subprocess
import threading
import time

@server.app.route('/api/package/restart', methods=['POST', 'OPTIONS'])
def restartController():
   try:
      if server.request.method != 'POST':
         return server.successed()
      body = server.request.get_json()
      pkg = body['pkg']
      ret = os.system('systemctl restart {}.service'.format(pkg))
      print('restart {}, ret = {}'.format(pkg, ret))
      return server.successed()
   except Exception as e:
      print(e)
      return server.failed()

@server.app.route('/api/package/install', methods=['POST', 'OPTIONS'])
def dpkgInstallPackage():
   """
   Install package by dpkg
   """
   try:
      if server.request.method != 'POST':
         return server.successed()
      body = server.request.get_json()
      pkg = body['pkg']
      path = 'uploadFiles/' + pkg
      print(path)

      # verify gpg sign
      cmd = f"""
         if command -v dpkg-sig 1>&2; then
            (dpkg-sig --verify {path} | grep -q "GOODSIG" || (echo "签名校验失败，禁止安装" 1>&2 && exit 1))
         else
            echo "未安装 dpkg-sig, 直接安装（兼容无 gpg 密钥的 RT 镜像安装 DEB 包）" 1>&2
            exit 0
         fi
         """
      process = subprocess.run(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
      if process.returncode != 0:
         err = process.stderr.decode('utf-8')
         print("verify package stderr:", err, end='')
         return server.failed(err)

      # install pkg
      cmd = f'dpkg -i {path}'
      process = subprocess.run(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
      if process.returncode != 0:
         err = process.stderr.decode('utf-8')
         print("install package stderr:", err, end='')
         return server.failed(err)
      
      out = process.stdout.decode('utf-8')
      print(out, end='')
      return server.successed()
   except Exception as e:
      print(e)
      return server.failed()

@server.app.route('/api/package/version', methods=['GET'])
def dpkgGetPackageVersion():
   """
   get package version
   """
   try:
      pkg = server.request.args.get('pkg')
      cmd = "dpkg-query -W -f='${Version}' " + pkg
      print(cmd)

      process = subprocess.run(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
      out = process.stdout.decode('utf-8')
      err = process.stderr.decode('utf-8')

      if process.returncode != 0:
         print("get package version stderr:", err, end='')
         return server.failed(err)
      print(out)
      return server.successed(body={'version': out})
   except Exception as e:
      print(e)
      return server.failed()
   
@server.app.route('/api/device/network', methods=['POST', 'OPTIONS'])
def modifyDeviceIp():
   try:
      if server.request.method != 'POST':
         return server.successed()
      body = server.request.get_json()
      ip = body['ip']
      netmask = body.get('netmask')
      gateway = body.get('gateway')
      with open('/etc/systemd/network/20-eth0.network', 'r+') as f:
         lines = f.readlines()
         print("Original network config lines:", lines)
         for i in range(len(lines)):
            if lines[i].startswith('Address='):
               lines[i] = f'Address={ip}\n'
            if netmask and lines[i].startswith('Netmask='):
               lines[i] = f'Netmask={netmask}\n'
            if gateway and lines[i].startswith('Gateway='):
               lines[i] = f'Gateway={gateway}\n'
         f.seek(0)
         f.writelines(lines)
         f.truncate()

      # 使用后台线程延迟重启网络服务，确保响应能够正常返回
      def restart_network():
         time.sleep(2)  # 延迟 2 秒，确保HTTP响应已发送
         cmd='systemctl restart systemd-networkd.service'
         process = subprocess.run(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
         if process.returncode != 0:
            err = process.stderr.decode('utf-8')
            print("restart network stderr:", err, end='')
         else:
            print("Network service restarted successfully")

      thread = threading.Thread(target=restart_network)
      thread.daemon = True
      thread.start()

      return server.successed()
   except Exception as e:
      print(e)
      return server.failed()
