import os
import subprocess
from time import sleep

def is_process_active(name: str) -> bool:
    """
    描述：
        检测程序是否在后台运行
    参数：
        name:str 程序名称
    """
    result = subprocess.run(f"pgrep -f -c {name}", shell=True, capture_output=True, text=True)
    count = int(result.stdout.strip())
    return count > 1 # self process will also be counted

REMOTE_CONTROL_PROCESS_NAME = "carm_remote"
def switch_remote_control(open:bool, data: dict) -> bool:
    """
    描述：
        启动双臂遥操程序
    参数：
        open:bool 关闭/启动
        data:{ip:str, mode:int, mirror:int} 数据
    """
    # start remote control process with given IP and mode, run it in background
    is_open = is_process_active(REMOTE_CONTROL_PROCESS_NAME)
    if open and not is_open:
        ip = data.get('ip', '127.0.0.1')
        mode = data.get('mode', 0)
        mirror = data.get('mirror', 0)
        if(mirror == 1):
            os.system(f"cd /usr/local/bin/carm_ws_ros2/arm_control_sdk && bash setup.bash && export LD_LIBRARY_PATH=/usr/local/bin/carm_ws_ros2/arm_control_sdk/lib && nohup ./bin/{REMOTE_CONTROL_PROCESS_NAME} --ip {ip} --mode {mode} --mirror {mirror} 2>&1 > nohup.out &")
        else:
            os.system(f"cd /usr/local/bin/carm_ws_ros2/arm_control_sdk && bash setup.bash && export LD_LIBRARY_PATH=/usr/local/bin/carm_ws_ros2/arm_control_sdk/lib && nohup ./bin/{REMOTE_CONTROL_PROCESS_NAME} --ip {ip} --mode {mode} 2>&1 > nohup.out &")
        sleep(0.2) # wait a moment to let the process start
        return is_process_active(REMOTE_CONTROL_PROCESS_NAME)
    elif is_open and not open:
        os.system(f"pkill -f {REMOTE_CONTROL_PROCESS_NAME}")
    return True

UNORDERED_GRAP_PROCESS_NAME = "grasp_node"
def switch_unordered_grap(open: bool, data: dict) -> bool:
    """
    描述：
        启动无序抓取后台程序
    参数：
        open:bool 关闭/启动
        data:{} 数据
    """
    is_open = is_process_active(UNORDERED_GRAP_PROCESS_NAME + ".py")
    if open and not is_open:
        #todo params
        sh_path = f"/home/cvte/Work/Simple/carm_grasp/scripts/{UNORDERED_GRAP_PROCESS_NAME}.sh"
        cmd = f"sudo -u cvte bash {sh_path}  2>&1 > ~/.nohup.out &"
        os.system(cmd)
        sleep(1) # wait a moment to let the process start
        return is_process_active(UNORDERED_GRAP_PROCESS_NAME + ".py")
    elif is_open and not open:
        print(f"kill {UNORDERED_GRAP_PROCESS_NAME}.py")
        os.system(f"pkill -f {UNORDERED_GRAP_PROCESS_NAME}.py")
    return True

# legal process list
PROCESS_MAP = {
   "remote_control": {"switch": switch_remote_control, 
                      "active": lambda:is_process_active(REMOTE_CONTROL_PROCESS_NAME),
                      "name": REMOTE_CONTROL_PROCESS_NAME},
   "unordered_grap": {"switch": switch_unordered_grap,
                      "active": lambda:is_process_active(UNORDERED_GRAP_PROCESS_NAME + ".py"),
                      "name": UNORDERED_GRAP_PROCESS_NAME + ".py"},
}

if __name__ == "__main__":
    print(is_process_active(REMOTE_CONTROL_PROCESS_NAME))