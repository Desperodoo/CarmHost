#ifndef __PARAM_MANAGER_H__
#define __PARAM_MANAGER_H__

#include <jsoncpp/json/json.h>
#include <map>
#include <stdint.h>
#include <string>
#include <vector>

typedef struct {
  std::string group_name;

  uint16_t dof;
  std::string eeffector_name;
} GroupParam_t;

typedef struct {
  uint16_t moveWinCnt;
  double moveThreshold;
} MoveParam_t;

typedef struct {
  uint32_t nodeId;
  double ratio;
  std::string defaultMode;
  std::string type;
  MoveParam_t MoveParam;
  std::string servo;
  float mit_kp;
  float mit_kd;
  float pv_vel;
  float pf_vel;
} AxisParam_t;

typedef struct {
  uint32_t nodeId;
  std::string defaultMode;
  double ratio;
  int ratio_I_Nm;
  int pv_vel_limit;
} EPGripper_t;

class ParamManger {
private:
  std::vector<GroupParam_t> groupParamList_;
  std::vector<AxisParam_t> axisParamList_;
  EPGripper_t ep_gripper_param_;

  std::string scenario_;

  std::string com_type_;

  double control_period_;

  std::string config_path_;

private:
  ParamManger();
  ~ParamManger();

  void printAllConfig();
  bool getJsonValueByFile(const std::string &file, Json::Value &value);
  bool loadAllConfig();
  bool loadScenarioConfig(const std::string &scenario);

public:
  static ParamManger &getInstance() {
    static ParamManger instance;
    return instance;
  }

  bool initParam(const std::string &config_dir);
  void setControlPeriod(double control_period) {
    control_period_ = control_period * 1000.0; //单位s转ms
  }
  void setScenarioName(std::string scenario) { scenario_ = scenario; }

  double getServerRecvRate();

  // Json::Value getConfig();
  // bool saveConfig(const Json::Value &config);
  std::vector<GroupParam_t> getGroupParamList() { return groupParamList_; }
  std::vector<AxisParam_t> getAxisParamList() { return axisParamList_; }
  EPGripper_t getEPGripperParam() { return ep_gripper_param_; }

  double getControlPeriod() { return control_period_; }
  std::string getScenarioName() { return scenario_; }
  std::string getCommunicationType() { return com_type_; }
};

#define motor_param_global ParamManger::getInstance()

#endif