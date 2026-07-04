import os
import sys
import argparse

import api.file
import api.functional
import api.configFile
import api.ethercat
import api.logFile
import api.process
import logging

try:
    import api.perception
    pass
except Exception as e:
    print('--------- exception stack --------------------')
    logging.exception(e)
    print('----------------------------------------------')
    pass

try:
    import api.joystick
    pass
except Exception as e:
    print('--------- exception stack --------------------')
    logging.exception(e)
    print('----------------------------------------------')
    pass

try:
    import api.factory_test
    print('[App] 工厂测试模块已加载')
except Exception as e:
    print('--------- exception stack --------------------')
    logging.exception(e)
    print('----------------------------------------------')
    print('factory test module not available')
    pass

import server

sys.path.append(os.path.dirname(os.path.abspath(__file__)))

#* 修改工作路径
os.chdir(server.workDir)

def handleProjectPath(project_type: str):
    print(f"Configuring for project type: {project_type}")
    if project_type == "ARM":
        pass
    elif project_type == "GMC":
        # 'controller': handleEnvVariable('${HOME}/carm_ws_ros2/install/carm_controller_multi/'),
        server.moduleAbsPath['controller'] = '/usr/local/bin/carm_ws_ros2/install/carm_controller_multi/'
        server.controllerLogDir=f"/usr/local/bin/carm_ws_ros2/carm_log/carm_controller_multi/"
    else:
        raise Exception('Unsupported project type: {}'.format(project_type))

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Run the CARM Backend server.')
    parser.add_argument('-H', '--host', type=str, default='0.0.0.0', help='Host to run the server on')
    parser.add_argument('-p', '--port', type=int, default=1999, help='Port to run the server on')
    parser.add_argument('-P', '--project', type=str, default="ARM", help='Project type: ARM or GMC')
    args = parser.parse_args()

    handleProjectPath(args.project)
    server.app.run(host=args.host, port=args.port)