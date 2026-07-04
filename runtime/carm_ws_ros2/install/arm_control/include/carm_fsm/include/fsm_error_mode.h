#pragma once

#include "fsm_abstract.h"

namespace carm_fsm {
class FsmErrorMode : public FsmAbstract {
public:
    FsmErrorMode(int index);
    ~FsmErrorMode(){};

    virtual bool onEnter() override;
    virtual bool run() override;
    virtual bool onExit() override;

private:
    int stop_delay_cnt = 0;
    bool planned = false;
    double dt = 0;
    std::vector<int> axis_stop_flag_;
    std::vector<double> joint_time_;
    std::vector<int> joint_dir_;
    std::vector<double> to_stop_acc_;
    std::vector<double> start_vel_;
};
}  // namespace carm_fsm