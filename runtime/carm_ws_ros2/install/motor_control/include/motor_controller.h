#ifndef __MOTOR_CONTROLLER_H__
#define __MOTOR_CONTROLLER_H__

// #include "carm_utilities/data_queue.hpp"
#include "log_time.h"
#include "master_can.h"
#include "motor.h"

#include <array>
#include <mutex>
#include <vector>

typedef struct {
  std::vector<double> motorPosition; // 单位：弧度或米
  std::vector<double> motorVelocity; // 单位：弧度/秒或米/秒
  std::vector<double> motorTorque;   // 单位：N*m
  std::vector<uint16_t> motorErrorCode;
  std::vector<std::string> motorErrorMsg;
  std::vector<uint8_t> motorOperationMode;
  std::vector<bool> isServoEnable;
  std::vector<int8_t> fsmMode;

  std::vector<double> mosTemperature;
  std::vector<double> motorTemperature;
  std::vector<double> motorVBus;

  uint8_t gripper_state;
  float gripper_pos;
  float gripper_vel;
  float gripper_tau;
  std::string gripper_err_str;
  bool gripper_connect;
} MotorInfo_t;

typedef struct {
  int index;
  double target;
} AxisTarget_t;

class MotorController : MasterCan {
private:
  std::mutex pos_mutex_;
  std::mutex cur_mutex_;
  std::mutex vel_mutex_;
  std::mutex pf_cur_mutex_;
  std::vector<std::vector<AxisTarget_t>> target_pos_queue_;
  std::vector<std::vector<AxisTarget_t>> target_cur_queue_;
  std::vector<std::vector<AxisTarget_t>> target_vel_queue_;
  std::vector<std::vector<AxisTarget_t>> pf_limit_cur_queue_;
  std::vector<Motor *> motorList_;

  double control_period_;

  uint32_t id_;
  static uint32_t id_counter_;

private:
  void setTargetPos(const std::vector<AxisTarget_t> &tar);
  void setTargetCur(const std::vector<AxisTarget_t> &tar);
  void setTargetVel(const std::vector<AxisTarget_t> &tar);
  void setPFLimitCur(const std::vector<AxisTarget_t> &tar);

  std::vector<AxisTarget_t> getTargetPos();
  std::vector<AxisTarget_t> getTargetCur();
  std::vector<AxisTarget_t> getTargetVel();
  std::vector<AxisTarget_t> getPFlimitCur();

public:
  MotorController(std::vector<Motor *> &motorList);
  ~MotorController();
  void setControlPeriod(double period) { control_period_ = period; }

  void cyclicTask();

  int getTargetPosCacheSize();
  int getTargetCurCacheSize();
  int getTargetVelCacheSize();
  int getPFLimitCurCacheSize();

  int addTargetPos(const std::vector<double> &target);
  int addTargetVel(const std::vector<double> &target);
  int addTargetCur(const std::vector<double> &target);
  int addPFLimitCur(const std::vector<double> &target);

  int addTargetPos(const std::vector<AxisTarget_t> &target);
  int addTargetVel(const std::vector<AxisTarget_t> &target);
  int addTargetCur(const std::vector<AxisTarget_t> &target);
  int addPFLimitCur(const std::vector<AxisTarget_t> &target);

  void clearCurQueue();
  void clearPosQueue();
  void clearVelQueue();
  void clearPFCurQueue();

  void getMotorInfo(MotorInfo_t &info);
  uint32_t getMotorNum();

  void setFsmNextMode(uint32_t motorId, int8_t mode);
  void setServoEnable(uint32_t motorId, bool enable);

  Motor *getMotor(uint32_t motorId);
};

#endif