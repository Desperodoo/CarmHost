from dataclasses import dataclass
import struct
import time
import argparse
from enum import Enum
import numpy as np
import threading

@dataclass
class CalibrationMode(Enum):
    """Calibration mode"""
    X_LEFT = 0
    X_RIGHT = 1
    X_FORWARD = 2
    X_BACKWARD = 3

@dataclass
class PoseData:
    """Pose data model"""
    timestamp: int
    x: float
    y: float
    z: float
    qx: float
    qy: float
    qz: float
    qw: float
    confidence: float
    linear_velocity_x: float
    linear_velocity_y: float
    linear_velocity_z: float
    angular_velocity_x: float
    angular_velocity_y: float
    angular_velocity_z: float
    acceleration_x: float
    acceleration_y: float
    acceleration_z: float

    def __init__(self, timestamp: int, x: float, y: float, z: float, qx: float, qy: float, qz: float, qw: float, confidence: float, linear_velocity_x: float, linear_velocity_y: float, linear_velocity_z: float, angular_velocity_x: float, angular_velocity_y: float, angular_velocity_z: float, acceleration_x: float, acceleration_y: float, acceleration_z: float):
        self.timestamp = timestamp
        self.x = x
        self.y = y
        self.z = z
        self.qx = qx
        self.qy = qy
        self.qz = qz
        self.qw = qw
        self.confidence = confidence
        self.linear_velocity_x = linear_velocity_x
        self.linear_velocity_y = linear_velocity_y
        self.linear_velocity_z = linear_velocity_z
        self.angular_velocity_x = angular_velocity_x
        self.angular_velocity_y = angular_velocity_y
        self.angular_velocity_z = angular_velocity_z
        self.acceleration_x = acceleration_x
        self.acceleration_y = acceleration_y
        self.acceleration_z = acceleration_z

    @classmethod
    def from_bytes(cls, data: bytes) -> 'PoseData':
        """
        Parse bytes data into PoseData object
        
        Args:
            data: Byte data
            
        Returns:
            PoseData: Parsed data object
        """
        # Parse data using little-endian
        # Format: <Qfffffffffffffffff
        # Q: uint64_t (timestamp)
        # f: float (remaining fields)
        fmt = '<Qfffffffffffffffff'
        values = struct.unpack(fmt, data)
        
        return cls(
            timestamp=values[0],
            x=values[1],
            y=values[2],
            z=values[3],
            qx=values[4],
            qy=values[5],
            qz=values[6],
            qw=values[7],
            confidence=values[8],
            linear_velocity_x=values[9],
            linear_velocity_y=values[10],
            linear_velocity_z=values[11],
            angular_velocity_x=values[12],
            angular_velocity_y=values[13],
            angular_velocity_z=values[14],
            acceleration_x=values[15],
            acceleration_y=values[16],
            acceleration_z=values[17]
        )

    def __str__(self) -> str:
        """Return formatted string representation"""
        return (
            f"PoseData(\n"
            f"  timestamp: {self.timestamp}\n"
            f"  position: ({self.x:.3f}, {self.y:.3f}, {self.z:.3f})\n"
            f"  quaternion: ({self.qx:.3f}, {self.qy:.3f}, {self.qz:.3f}, {self.qw:.3f})\n"
            f"  confidence: {self.confidence:.3f}\n"
            f"  linear_velocity: ({self.linear_velocity_x:.3f}, {self.linear_velocity_y:.3f}, {self.linear_velocity_z:.3f})\n"
            f"  angular_velocity: ({self.angular_velocity_x:.3f}, {self.angular_velocity_y:.3f}, {self.angular_velocity_z:.3f})\n"
            f"  acceleration: ({self.acceleration_x:.3f}, {self.acceleration_y:.3f}, {self.acceleration_z:.3f})\n"
            f")"
        )

@dataclass
class ButtonStatus:
    """Controller button status structure"""
    timestamp: int
    btn_xa: bool
    btn_yb: bool
    menu_capture: bool
    joystick_z: bool
    reserve: int
    trigger: int
    grip: int
    joystick_x: int
    joystick_y: int
    def __init__(self, timestamp: int, btn_xa: bool, btn_yb: bool, menu_capture: bool, joystick_z: bool, reserve: int, trigger: int, grip: int, joystick_x: int, joystick_y: int):
        self.timestamp = timestamp
        self.btn_xa = btn_xa
        self.btn_yb = btn_yb
        self.menu_capture = menu_capture
        self.joystick_z = joystick_z
        self.reserve = reserve
        self.trigger = trigger
        self.grip = grip
        self.joystick_x = joystick_x
        self.joystick_y = joystick_y

    @classmethod
    def from_bytes(cls, data: bytes):
        """Parse button status from bytes"""
        # Parse data using little-endian
        timestamp, button_flags, trigger, grip, joystick_x, joystick_y = struct.unpack('<QBBBBB', data)
        
        # Parse button flags
        btn_xa = bool(button_flags & 0x01)
        btn_yb = bool(button_flags & 0x02)
        menu_capture = bool(button_flags & 0x04)
        joystick_z = bool(button_flags & 0x08)
        reserve = (button_flags >> 4) & 0x0F

        return cls(
            timestamp=timestamp,
            btn_xa=btn_xa,
            btn_yb=btn_yb,
            menu_capture=menu_capture,
            joystick_z=joystick_z,
            reserve=reserve,
            trigger=trigger,
            grip=grip,
            joystick_x=joystick_x,
            joystick_y=joystick_y
        )

    def __str__(self):
        """Return string representation of button status"""
        return (f"ButtonStatus(timestamp={self.timestamp}, "
                f"XA={self.btn_xa}, YB={self.btn_yb}, "
                f"Menu/Capture={self.menu_capture}, "
                f"JoystickZ={self.joystick_z}, "
                f"Trigger={self.trigger}, Grip={self.grip}, "
                f"JoystickX={self.joystick_x}, JoystickY={self.joystick_y})") 

@dataclass
class SurrealDataPublisher:
    def __init__(self, args, rate=100):
        import svar

        self.lcm = svar.load('svar_lcm')
        self.node = self.lcm.Node("surreal_data_model")
        surreal_topic = args.surreal_topic
        end_topic = args.end_topic
        end_cmd = args.end_cmd
        self.pub = self.node.create_publisher(surreal_topic,"")
        self.sub_end = self.node.create_subscription(end_topic, 1, lambda msg: self.cbk_end(msg))
        self.sub_end_cmd = self.node.create_subscription(end_cmd, 1, lambda msg: self.cbk_end_cmd(msg))
        self.rate = rate
        self.end_pose = None
        self.diff_cbk = None
        # while 1:
        #   self.lcm.spinSome(self.node)
        #   time.sleep(0.001)
        self.lcm_thread = threading.Thread(target=self.handle, daemon=True)
        self.lcm_thread.start()

    def cbk_end(self, msg):
        self.end_pose = msg
        # print("end:", msg)

    def cbk_end_cmd(self,msg):
        end_cmd = self.get_pose(msg)
        end = self.get_pose(self.end_pose)

        diff = np.array(end_cmd)[0:3] - np.array(end)[0:3]
        print("end_cmd:", end_cmd,"diff:", diff)

        if self.diff_cbk:
            self.diff_cbk(diff)

    def get_pose(self, msg):
        position = msg["position"]

        if type(position) != tuple:
            position = np.frombuffer(position,dtype="float64").tolist()
        return position

    def handle(self):
        while 1:
            self.lcm.spinSome(self.node)
            time.sleep(0.001)

    def create_surreal_data(self, poseData: PoseData, buttonStatus: ButtonStatus, calibration: CalibrationMode):
        """Create Surreal data from PoseData and ButtonStatus"""
        surrealData = {
            'timestamp': time.time(),
            'poseData': {
                    'x': poseData.x,
                    'y': poseData.y,
                    'z': poseData.z,
                    'qx': poseData.qx,
                    'qy': poseData.qy,
                    'qz': poseData.qz,
                    'qw': poseData.qw
                },
            'buttonStatus': {
                    'btn_xa': buttonStatus.btn_xa,
                    'btn_yb': buttonStatus.btn_yb,
                    'menu_capture': buttonStatus.menu_capture,
                    'joystick_z': buttonStatus.joystick_z,
                    'reserve': buttonStatus.reserve,
                    'trigger': buttonStatus.trigger,
                    'grip': buttonStatus.grip,
                    'joystick_x': buttonStatus.joystick_x,
                    'joystick_y': buttonStatus.joystick_y
                },
            'Calibration': calibration.value
            }
        return surrealData

    def run(self):
        """Main loop for publishing VR information"""
        try:
            print("VR Publisher started")
            while True:
                poseData = PoseData(1, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0)
                buttonStatus = ButtonStatus(1, False, False, False, False, 0, 0, 0, 0, 0)
                calibration = CalibrationMode.X_LEFT
                surrealData = self.create_surreal_data(poseData, buttonStatus, calibration)
                self.pub.publish(surrealData)
                print(surrealData)
                # Sleep to maintain the publishing rate
                time.sleep(1/self.rate)
        except KeyboardInterrupt:
            print("\nVR Subscriber stopped by user")
        except Exception as e:
            print(f"Error in main loop: {e}")

if __name__ == '__main__':
    # 命令行参数
    parser = argparse.ArgumentParser()
    parser.add_argument("--rate", type=int, default=1)
    args = parser.parse_args()
    # 创建VR发布器
    vr_publisher = SurrealDataPublisher(args.rate)
    # 运行VR发布器
    vr_publisher.run()