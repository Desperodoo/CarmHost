#pragma once
#include <memory>

#include "carm_abstract_kinematics.h"
#include "types/carm_state_define.h"
#include "param_config.h"

class ToolCoordinateCalibrator {
public:
    ToolCoordinateCalibrator(int index);
    ~ToolCoordinateCalibrator();

    bool calibrate(int tool_index, int type, const std::vector<std::vector<double>>& pos_list);
private:
    enum class CoordinateType { Position = 0, Posture };
    int arm_index_;

    std::shared_ptr<kine::CarmAbstractKinematics> ptr_kinematics_;
};
class ToolCoordinateCalibratorManager{
public:
    static ToolCoordinateCalibratorManager& getInstance(){
        static ToolCoordinateCalibratorManager instance;
        return instance;
    }
    std::shared_ptr<ToolCoordinateCalibrator> getToolCalibrator(int index){
        if(index < 0 || index >= tool_calibrators_.size()){
            return nullptr;
        }
        return tool_calibrators_[index];
    }
    std::shared_ptr<ToolCoordinateCalibrator> operator[](int index){
        return getToolCalibrator(index);
    }
private:
    ToolCoordinateCalibratorManager(){
        assignToolCalibrator();
    }
    ~ToolCoordinateCalibratorManager(){}
    void assignToolCalibrator(){
        tool_calibrators_.resize(param_global.arm_number);
        for(int i = 0; i < param_global.arm_number; i++){
            tool_calibrators_[i] = std::make_shared<ToolCoordinateCalibrator>(i);
        }
    }
private:
    std::vector<std::shared_ptr<ToolCoordinateCalibrator>> tool_calibrators_;

};

#define tool_calibrator_global ToolCoordinateCalibratorManager::getInstance()