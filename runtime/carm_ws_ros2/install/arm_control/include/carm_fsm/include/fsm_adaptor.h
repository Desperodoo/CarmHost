#pragma once

#include <map>

#include "fsm_abstract.h"
namespace carm_fsm {
class FsmAdaptor {
private:
    std::map<FsmMode, FsmAbstract*> fsm_map;
    FsmAbstract* current_fsm;
    FsmMode next_fsm_mode;

    int arm_index_;
    int arm_dof_;

public:
    FsmAdaptor(int index);
    ~FsmAdaptor(){};

    FsmAbstract* getFsm(FsmMode mode) { return fsm_map[mode]; }

    void updateFsmMode(FsmMode mode);

    bool run();

    FsmAbstract* getCurrentFsm() { return current_fsm; }

    void syncRobotState(const carm::RobotState& robot_state);
    void updateActualRobotState(const carm::RobotState& robot_state);
    carm::RobotState getOutputRobotState();
};
}  // namespace carm_fsm