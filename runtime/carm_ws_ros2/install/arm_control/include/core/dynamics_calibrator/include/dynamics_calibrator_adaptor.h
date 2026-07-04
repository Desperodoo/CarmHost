#pragma once

#include "sw_dynamics_calibrator.h"

class DynamicsCalibratorAdaptor {
private:
    std::vector<std::shared_ptr<AbstractDynamicsCalibrator>> dynamics_calibrator_ptr_list_;

public:
    DynamicsCalibratorAdaptor() {}
    ~DynamicsCalibratorAdaptor() {}
    static DynamicsCalibratorAdaptor& getInstance() {
        static DynamicsCalibratorAdaptor k;
        return k;
    }
    bool addRobot(const std::string arm_name, const std::string& model_type) {
        ModelTypeEnum current_model_type;
        int robot_type = carm::str_2_enum(model_type_str, model_type);
        if (robot_type != INT_MAX) {
            current_model_type = (ModelTypeEnum) robot_type;
            minfo("DynamicsCalibratorAdaptor add robot %s", arm_name.c_str());
        } else {
            current_model_type = ModelTypeEnum::none;
            mwarn("动力学不支持机器人%s", arm_name.c_str());
            return false;
        }

        std::shared_ptr<AbstractDynamicsCalibrator> dynamics_calibrator_ptr = nullptr;
        switch (current_model_type) {
        case ModelTypeEnum::sw: {
            dynamics_calibrator_ptr = std::make_shared<SwDynamicsCalibrator>(arm_name);
            break;
        }
        default: {
            dynamics_calibrator_ptr = nullptr;
            mwarn("动力学不支持机器人%s", arm_name.c_str());
            return false;
        }
        }

        dynamics_calibrator_ptr_list_.push_back(dynamics_calibrator_ptr);
        minfo("DynamicsCalibratorAdaptor add robot %s, dynamics_calibrator_ptr valid %b",
              arm_name.c_str(),
              dynamics_calibrator_ptr != nullptr);
        return true;
    }

    std::shared_ptr<AbstractDynamicsCalibrator> getDynamicsPtr(int index) {
        if (index < dynamics_calibrator_ptr_list_.size())
            return dynamics_calibrator_ptr_list_[index];
        else
            return nullptr;
    }
    std::shared_ptr<AbstractDynamicsCalibrator> getDynamicsPtr(const std::string& robot) {
        for (auto k : dynamics_calibrator_ptr_list_) {
            if (k->getRobotName() == robot) {
                return k;
            }
        }
        return nullptr;
    }
    std::shared_ptr<AbstractDynamicsCalibrator> operator[](int index) {
        if (index < dynamics_calibrator_ptr_list_.size())
            return dynamics_calibrator_ptr_list_[index];
        else
            return nullptr;
    }
    std::shared_ptr<AbstractDynamicsCalibrator> operator[](const std::string& robot) {
        for (auto k : dynamics_calibrator_ptr_list_) {
            if (k->getRobotName() == robot) {
                return k;
            }
        }
        return nullptr;
    }
    std::vector<std::shared_ptr<AbstractDynamicsCalibrator>> getDynamicsPtrList() {
        return dynamics_calibrator_ptr_list_;
    }
};

#define dynamics_calibrator_global DynamicsCalibratorAdaptor::getInstance()