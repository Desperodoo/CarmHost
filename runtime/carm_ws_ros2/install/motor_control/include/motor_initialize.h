#pragma once

#include <iostream>
#include <mutex>
#include <thread>

#include "motor_controller.h"
#include "param_manager.h"

class Server;

class MotorInitialize {
public:
  MotorInitialize();
  ~MotorInitialize();

  static int init(const std::string &path, std::string motor_scenario,
                  double control_period);
  static int initMotorServer();
  static void release();

  static Server *getServer();
  static std::vector<MotorController *> getMotorController();

  static MotorController *getMotorController(int index);

  static bool isMotorReady();

private:
};