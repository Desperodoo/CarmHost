#pragma once
#include <Eigen/Dense>
#include <array>
#include <memory>

#include "abstract_dynamics_calibrator.h"

class SwDynamicsCalibrator : public AbstractDynamicsCalibrator {
public:
    SwDynamicsCalibrator(const std::string robot_name) : AbstractDynamicsCalibrator(robot_name){};
    ~SwDynamicsCalibrator(){};

    std::vector<std::vector<double>> loadCSV(std::string file_name);

    virtual void calibrate() override;
    virtual void calibratePayload(const int tool_index) override;
};