
#pragma once
#include "kinematics_adaptor.h"
#include "log_manager.h"
#include "sw_six_dynamics.h"

namespace dynamics {
class DynamicsAdaptor {
private:
    std::vector<std::shared_ptr<AbstractDynamics>> dynamics_ptr_list_;

public:
    DynamicsAdaptor() {}
    ~DynamicsAdaptor() {}
    static dynamics::DynamicsAdaptor& getInstance() {
        static dynamics::DynamicsAdaptor k;
        return k;
    }
    bool addRobot(const std::string arm_name, const std::string& model_type) {
        ModelTypeEnum current_model_type;
        int robot_type = carm::str_2_enum(model_type_str, model_type);
        if (robot_type != INT_MAX) {
            current_model_type = (ModelTypeEnum) robot_type;
            minfo("DynamicsAdaptor add robot %s", arm_name.c_str());
        } else {
            current_model_type = ModelTypeEnum::none;
            mwarn("动力学不支持机器人%s", arm_name.c_str());
            return false;
        }

        std::shared_ptr<AbstractDynamics> dynamics_ptr = nullptr;
        switch (current_model_type) {
        case ModelTypeEnum::sw: {
            dynamics_ptr = std::make_shared<SwSixDynamics>(arm_name);
            break;
        }
        default: {
            dynamics_ptr = nullptr;
            mwarn("动力学不支持机器人%s", arm_name.c_str());
            return false;
        }
        }

        dynamics_ptr_list_.push_back(dynamics_ptr);
        minfo("DynamicsAdaptor add robot %s, dynamics ptr valid %b",
              arm_name.c_str(),
              dynamics_ptr != nullptr);
        return true;
    }

    std::shared_ptr<AbstractDynamics> getDynamicsPtr(int index) {
        if (index < dynamics_ptr_list_.size())
            return dynamics_ptr_list_[index];
        else
            return nullptr;
    }
    std::shared_ptr<AbstractDynamics> getDynamicsPtr(const std::string& robot) {
        for (auto k : dynamics_ptr_list_) {
            if (k->getRobotName() == robot) {
                return k;
            }
        }
        return nullptr;
    }
    std::shared_ptr<AbstractDynamics> operator[](int index) {
        if (index < dynamics_ptr_list_.size())
            return dynamics_ptr_list_[index];
        else
            return nullptr;
    }
    std::shared_ptr<AbstractDynamics> operator[](const std::string& robot) {
        for (auto k : dynamics_ptr_list_) {
            if (k->getRobotName() == robot) {
                return k;
            }
        }
        return nullptr;
    }
    std::vector<std::shared_ptr<AbstractDynamics>> getDynamicsPtrList() {
        return dynamics_ptr_list_;
    }
};
}  // namespace dynamics

#define dynamics_adaptor_global dynamics::DynamicsAdaptor::getInstance()