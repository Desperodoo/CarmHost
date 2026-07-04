#ifndef __MASTER_CAN_H__
#define __MASTER_CAN_H__

#include "damiao.h"
#include "motor.h"
#include "param_manager.h"

#include <functional>
#include <stdint.h>
#include <string>
#include <vector>

struct MotorOdMap;

typedef struct {
  MotorOdMap *motorData;
  uint8_t nodeId;
  uint8_t type;
  float mit_kp;
  float mit_kd;
  float pv_vel;
  float pf_vel;
} MotorSlaveConfig_t;

typedef struct {
  int8_t gripper_state = 0;
  float gripper_pos = 0;
  float gripper_vel = 0;
  float gripper_tau = 0;
  bool is_connect = false;
  bool gripper_enable_cmd = false;
  bool gripper_is_drag = false;
  double gripper_pos_cmd = 0;
  double gripper_tau_cmd = 0;

  std::string err_str = "";
} GripperData_t;

class MasterCan {
private:
  damiao::DM_Motor_Control dm_;

  std::vector<MotorSlaveConfig_t> motorSlaveList_;
  std::vector<damiao::DM_Motor *> dmMotorList_;

  std::function<void()> callback_;
  unsigned int counter_;
  bool initialized_;

  double cycletime_ms_;

  // 关于夹抓
  EPGripper_t ep_gripper_param_;
  damiao::DM_Motor *dmGripper_;
  GripperData_t gripperData_;

public:
  MasterCan();
  ~MasterCan();

  bool activateMaster();
  void registerCyclicCallback(std::function<void()> func);
  void exitCyclicTask();
  void executeCyclicTask();

  bool addMotorSlave(MotorSlaveConfig_t &config);
  void setControlPeriod(double period_ms);
  bool setZeroPosition(const int axis_id = -1);

  // 关节2特殊处理偏置
  float joint_offset = 6.2832;
  bool j2_is_reverse = false;

  // 关节3特殊处理偏置
  bool j3_is_reverse = false;

  // gripper相关
  bool setGripperCtr(double gripper_pos, double gripper_tau) {
    gripperData_.gripper_pos_cmd = gripper_pos;
    gripperData_.gripper_tau_cmd = gripper_tau;

    if (gripperData_.gripper_state == 1)
      return true;
    return false;
  }
  void getGripperData(GripperData_t &gripper_data) {
    gripper_data = gripperData_;
  }
  void setGripperEnable(bool enable) {
    gripperData_.gripper_enable_cmd = enable;
  }
  void setGripperDragMode(bool is_drag_mode) {
    gripperData_.gripper_is_drag = is_drag_mode;
    if (!is_drag_mode) {
      dm_.switchControlMode(*dmGripper_, damiao::POS_FORCE_MODE);
    } else {
      dm_.switchControlMode(*dmGripper_, damiao::MIT_MODE);
    }
  }

  void clearServoCnt() {
    for (auto it = dm_.servo_cnt_.begin(); it != dm_.servo_cnt_.end(); ++it) {
      it->second = 0;
    }
  }

private:
  struct timespec timespec_add(struct timespec time1, struct timespec time2);
  void readProcessData();
  void writeProcessData();

  void epGripperProcess();

  float limitValue(float target, float limit);
};

#endif // __MASTER_CAN_H__