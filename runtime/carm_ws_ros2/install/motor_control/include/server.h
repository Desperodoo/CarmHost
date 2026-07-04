#ifndef __SERVER_H__
#define __SERVER_H__

#include "master_can.h"
#include "motor_controller.h"
#include <functional>
#include <map>
#include <string>

class MotorController;

class Server {
private:
  std::vector<MotorController *> controllerList_;
  MasterCan *master_;

public:
  Server(std::vector<MotorController *> controllerList, MasterCan *master);
  ~Server();

  int localSetServoAngles(long unsigned int index,
                          const std::vector<double> &target_pos);
  int localSetServoCurrent(long unsigned int index,
                           const std::vector<double> &target_cur);
  int localSetServoVelocity(long unsigned int index,
                            const std::vector<double> &target_vel);
  int localSetServoPFLimitCurrent(long unsigned int index,
                                  const std::vector<double> &target_cur);

  bool localGetMotorInfo(long unsigned int index, MotorInfo_t &motor_info);

  bool localSetZeroPosition(const int index, const int axis_id);

  std::vector<int> loaclCheckDmMotorId(const int index);

  bool localSetGripperCtr(const int index, const double gripper_pos,
                          const double gripper_tau);

  bool localClearError(const int index);

  bool localSetServoEnabled(const int index, const bool flag);

  bool localSetControlMode(const int index, const int mode);

  int getCacheSizePos(long unsigned int index);
  int getCacheSizeCur(long unsigned int index);
  int getCacheSizeVel(long unsigned int index);
};

#endif