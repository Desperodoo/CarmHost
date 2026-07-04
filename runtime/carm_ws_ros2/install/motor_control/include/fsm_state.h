#ifndef __FSM_STATE_H__
#define __FSM_STATE_H__

#include <functional>
#include <string>

typedef enum {
  FSM_STAGE_ENTER,
  FSM_STAGE_EXIT,
  FSM_STAGE_RUN,
  FSM_STAGE_UNKNOWN
} FsmStage;

class FsmState {
private:
  std::string name_;

  FsmStage stage_;

  std::function<bool()> enter_;
  std::function<bool()> exit_;
  std::function<void()> execute_;

public:
  FsmState(std::string name, std::function<bool()> enter,
           std::function<bool()> exit, std::function<void()> execute);
  ~FsmState();

  std::string getString();

  bool onEnter();
  bool onExit();
  void run();
};

#endif