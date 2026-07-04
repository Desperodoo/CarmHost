#ifndef __MOTOR_H__
#define __MOTOR_H__

#include <stdint.h>
#include <string>
#include <vector>

#include "fsm_core.h"

typedef enum {
  MOTOR_TYPE_LINEAR, /* 直线类型 */
  MOTOR_TYPE_ROTARY, /* 旋转类型 */
} MotorType;

typedef enum { OM_MIT = 1, OM_PV = 2, OM_VEL = 3, OM_PF = 4 } OperationMode;
typedef enum {
  FSM_MODE_M_ERROR = -1, //错误，异常
  FSM_MODE_M_IDLE,       //空闲状态
  FSM_MODE_M_POSITION,   //点位控制模式
  FSM_MODE_M_MIT,        // MIT控制模式
  FSM_MODE_M_CURRENT,    //电流控制
  FSM_MODE_M_PF,         // 力位混合模式
} FsmModeMotor;

static std::map<FsmModeMotor, std::string> fsm_mode_motor_str_map{
    {FSM_MODE_M_ERROR, "ERROR"},       {FSM_MODE_M_IDLE, "IDLE"},
    {FSM_MODE_M_POSITION, "POSITION"}, {FSM_MODE_M_CURRENT, "CURRENT"},
    {FSM_MODE_M_MIT, "MIT"},           {FSM_MODE_M_PF, "PF"}};

static std::map<FsmModeMotor, OperationMode> fsm_operation_map{
    {FsmModeMotor::FSM_MODE_M_ERROR, OperationMode::OM_PV},
    {FsmModeMotor::FSM_MODE_M_IDLE, OperationMode::OM_PV},
    {FsmModeMotor::FSM_MODE_M_POSITION, OperationMode::OM_PV},
    {FsmModeMotor::FSM_MODE_M_CURRENT, OperationMode::OM_MIT},
    {FsmModeMotor::FSM_MODE_M_MIT, OperationMode::OM_MIT},
    {FsmModeMotor::FSM_MODE_M_PF, OperationMode::OM_PF},
};

typedef struct MotorOdMap {
  float targetPosition;
  float targetVelocity;
  float targetTorque;
  float pfLimitTorque;

  float actualPosition;
  float actualVelocity;
  float actualTorque;

  uint8_t currentFsmMode; // 状态机模式
  uint8_t targetControlMode;
  bool targetServoStatus;

  uint8_t actualControlMode; // 伺服内部的控制模式
  bool actualServoStatus;

  uint16_t errorCode;
  std::string errorStr;
} MotorOdMap_t;

typedef struct {
  uint32_t id;
  MotorType type;
  double ratio;
  std::string defaultMode;
  uint32_t supportedOperateMode;
  uint16_t moveWinCnt;
  double moveThreshold;
} MotorParam_t;

class Motor {
private:
  MotorOdMap_t odMap_;

  MotorType type_;
  double ratio_; // 直线类型：脉冲个数/米；旋转类型：脉冲个数/弧度
  FsmModeMotor defauleMode_;

  uint32_t id_;

  FsmCore fsm_;
  int8_t fsmMode_last_;

  bool isServoEnable_;
  bool isServoEnable_last_;
  bool servoCtrl_;

  bool isOnError_;
  bool isOnError_last_;

  uint16_t errorCode_last_;
  uint8_t operationMode_last_;

  double target_pos_;
  double target_cur_;
  double target_vel_;
  double pf_limit_cur_;

  bool isValidPos_;
  bool isValidCur_;
  bool isValidVel_;
  bool isValidPFCur_;

  bool moving_;
  int16_t moveCnt_;
  uint16_t moveWinCnt_;
  double moveThreshold_;

public:
  Motor(MotorParam_t &param);
  ~Motor();

  MotorOdMap_t *getMotorOdMap();
  MotorType getMotorType();
  uint32_t getId();

  void setTargetPos(const double &target);
  void setTargetCur(const double &target);
  void setTargetVel(const double &target);
  void setPFLimitCur(const double &target);

  uint8_t getActualControlMode();
  uint16_t getErrorCode();
  bool getServoStatus();

  double getActualPosition(); // 单位：弧度或米
  double getActualVelocity(); // 单位：弧度/秒或米/秒
  double getActualTorque();   // 单位：0.1%额定转矩

  double getRatio();

  std::string getErrorStr();

  void setFsmNextMode(int8_t mode);
  std::string getCurrentFsmModeName();

  void setServoEnable(bool enable);
  bool isServoEnable();
  bool isMoving();
  int8_t getFsmMode();

  void cyclicTask();

private:
  void setTargetControlMode(uint8_t controlMode);
  void setTargetPosition(double pos); // rad或m
  void setTargetVelocity(double vel); // rad/s或m/s
  void setTargetTorque(double t);
  void setPFLimitTorque(double t);

  void printStatus();

  bool syncOperationMode(OperationMode mode);
  void clearError();
  void checkFault();
  void checkServo();
  void enableServo();
  void disableServo();
  void servoControl();
  void checkMoving();

  bool enterIdleMode();
  void executeIdleMode();

  bool enterPositionMode();
  bool exitPositionMode();
  void executePositionMode();

  bool enterCurrentMode();
  bool exitCurrentMode();
  void executeCurrentMode();

  bool enterErrorMode();
  bool exitErrorMode();
  void executeErrorMode();

  bool enterMITMode();
  bool exitMITMode();
  void executeMITMode();

  bool enterPFMode();
  bool exitPFMode();
  void executePFMode();
};

#endif