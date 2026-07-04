#pragma once
#include <array>

#include "carm_abstract_kinematics.h"
#include "types/carm_state_define.h"
#include "param_config.h"

class UserCoordinateCalibrator {
public:
    UserCoordinateCalibrator(int index);
    ~UserCoordinateCalibrator();

    bool calibrate(int user_index, int tool_index, const std::array<std::vector<double>, 3>& record_pos, int is_cart, int ref_axis_index);

private:
    int arm_index_;
    std::shared_ptr<kine::CarmAbstractKinematics> ptr_kinematics_;
};

class UserCoordinateCalibratorManager{
public:
    static UserCoordinateCalibratorManager& getInstance(){
        static UserCoordinateCalibratorManager instance;
        return instance;
    }
    std::shared_ptr<UserCoordinateCalibrator> getUserCalibrator(int index){
        if(index < 0 || index >= user_calibrators_.size()){
            return nullptr;
        }
        return user_calibrators_[index];
    }
    std::shared_ptr<UserCoordinateCalibrator> operator[](int index){
        return getUserCalibrator(index);
    }
private:
    UserCoordinateCalibratorManager(){
        assignUserCalibrator();
    }
    ~UserCoordinateCalibratorManager(){}
    void assignUserCalibrator(){
        user_calibrators_.resize(param_global.arm_number);
        for(int i = 0; i < param_global.arm_number; i++){
            user_calibrators_[i] = std::make_shared<UserCoordinateCalibrator>(i);
        }
    }
private:
    std::vector<std::shared_ptr<UserCoordinateCalibrator>> user_calibrators_;

};

#define user_calibrator_global UserCoordinateCalibratorManager::getInstance()