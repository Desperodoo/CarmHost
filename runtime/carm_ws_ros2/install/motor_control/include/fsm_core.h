#ifndef __FSM_CORE_H__
#define __FSM_CORE_H__

#include "fsm_state.h"
#include <map>

class FsmCore {
private:
  std::map<int8_t, FsmState *> fsm_map_;
  int8_t current_mode_;
  int8_t next_mode_;
  bool isReady;

  uint8_t id_;
  static uint8_t id_counter_;

public:
  FsmCore(/* args */);
  ~FsmCore();

  void addFsmState(int8_t mode, std::string name, std::function<bool()> enter,
                   std::function<bool()> exit, std::function<void()> execute);

  void run();

  void setNextMode(int8_t mode);
  int8_t getCurrentMode();
  std::string getCurrentModeName();
};

#endif