from hik_camera.obj_detect import ObjDetect, CvShow
from hik_camera.hik_camera import HikCamera
import argparse
import signal, sys
import yaml
import os

offsetx = 0
offsety = 0
def get_args():
    parser = argparse.ArgumentParser()
    parser.add_argument("-i", "--ip", type=str, default="", help="camera ip address")
    parser.add_argument("-w", "--width", type=int, default=1200, help="image width")
    parser.add_argument("-l", "--list_file", type=str, default=None, help="object class list yaml for linemod")
    parser.add_argument("-t", "--template_dir", type=str, default=None, help="folder to store templates info")
    return parser.parse_args()

class Hik(HikCamera):
    def setting(self):
        # self.setitem("GevSCPD", 200)  # 包延时, 单位 ns, 防止丢包, 6 个百万像素相机推荐 15000
        # self.set_OptimalPacketSize()  # 最优包大小

        # self.setitem("ExposureAuto", "Continuous")
        self.setitem("ExposureAuto", "Off")
        self.setitem("ExposureTime", 30000)

        img_info_path = "/home/wang/carm_frontend/src/hik_camera/config/img_info.yaml"
        try:
            with open(img_info_path, "r") as f:
                img_info = yaml.load(f, Loader=yaml.FullLoader)
                self.setitem("Width", img_info["Width"])
                self.setitem("Height", img_info["Height"])
                self.setitem("OffsetX", img_info["OffsetX"])
                self.setitem("OffsetY", img_info["OffsetY"])
                offsetx = img_info["OffsetX"]
                offsety = img_info["OffsetY"]
        except:
            print("Failed to open file %s" % img_info_path)

        try:
            self.set_rgb()  # 取 RGB 图
            print("set rgb image success")
        except AssertionError:
            self.set_raw(8)  # 有的相机不支持 RGB, 只支持 raw 图
            print("set raw Bayer GR8 success")


args = get_args()
print(args)

ip = args.ip
if ip == "":
    ips = Hik.get_all_ips()
    if len(ips) == 0:
        print("No camera found")
        exit()
    print("All camera IP adresses:", ips)
    ip = ips[0]
    # ip = '10.42.0.103'

cam = Hik(ip)

# intial the object detection model
# find package root path for hik_camera
hik_repo_root = "/home/wang/carm_frontend/src/hik_camera/"
cam_params =  hik_repo_root + "config/params.yaml"

# 如果使用模板匹配方法，需要设置模板路径
if args.list_file is None or args.template_dir is None:
    args.list_file = os.path.join(hik_repo_root, "data/templates/list.txt")
    args.template_dir = os.path.join(hik_repo_root, "data/templates/")

model = ObjDetect(cam=cam, calib_file=cam_params, offsetx=offsetx, offsety=offsety, list_file=args.list_file, template_dir=args.template_dir)

# model.set_rgb_size(args.width)

# start detect color until press 'q' on window
# with CvShow() as cvshow:
#     for key in cvshow:
#         if key == "q":
#             model.stop()
#             break
#         img = model.detect_color()
#         cvshow.imshow(img)


#* catch ctrl+c
def signalHandler(sig, frame):
    print('catch SIGINT, system exits')
    model.stop()
    sys.exit(0)

signal.signal(signal.SIGINT, signalHandler)

print("================ Done ================")
