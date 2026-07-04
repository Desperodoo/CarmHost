/**
 * @file planning_loop.h
 * @author nixiaowei (nixiaowei@cvte.com)
 * @brief
 * @version 0.1
 * @date 2023-12-29
 *
 * @copyright Copyright (c) 2023
 *
 */
#pragma once

#include "carm_initialize_interface.h"
#include "interface/base_request_interface.h"
#include "interface/itool_user_interface.h"
#include "kinematics_adaptor.h"
#include "log_manager.h"
#include "log_time.h"
#include "param_config.h"
#include "sequence_actuator.h"
#include "thread_driver/thread_runnable.h"
#include "types/carm_state_define.h"
#include "types/macro_define.h"
#include "types/trajectory_typedef.h"

class InterpolatorAdaptorManager;
namespace carm {
class PlanningLoop : public BackgroundRunnable, public iInitializable {
public:
    PlanningLoop();
    ~PlanningLoop() {}

    void setInterpolatorAdaptorManager(
            std::shared_ptr<InterpolatorAdaptorManager> interpolator_adaptor_manager) {
        interpolator_adaptor_manager_ = interpolator_adaptor_manager;
    }

    virtual bool onInitialize() override;
    virtual void onStart() override;
    virtual void onDestory() override;

    virtual void bRun() override;

private:
    // bool isSameJointPoint ( double* angle1, double* angle2 );
    int taskPreProcess(int index, const TaskIdentifyInfo& task_info);

private:
    std::shared_ptr<InterpolatorAdaptorManager> interpolator_adaptor_manager_;
};
}  // namespace carm