
#pragma once

#include <toppra/parametrizer/const_accel.hpp>
#include <toppra/toppra.hpp>

#include "carm_abstract_kinematics.h"
#include "carm_interpolator_abstract.h"

class ToppraInterpolator : public InterpolatorAbstract {
public:
    ToppraInterpolator();
    ~ToppraInterpolator();
    virtual InterpolatorState init(MotionCommand& cmd) override;

    virtual InterpolatorState runOnline(carm::PosInformation& interpolatePos) override;
    virtual void setExtraProperty(const Json::Value& params) override;
    virtual void reset() override;

private:
    virtual void initialize();

    void setTimeBase(toppra::Vector& t_base);
    void grepPointsWithCartDis(WaypointsInformation& waypoints, double cart_dis, double ori_dis);
    void grepPointsJointDis(WaypointsInformation& waypoints, double joint_dis);
    void grepPointsWithNbr(WaypointsInformation& waypoints, int max_nbr);
    void grepSamePoints(WaypointsInformation& waypoints);

private:
    int total_axis_size_ = 0;

    bool grep_with_dis_ = false;
    double grep_cart_dis_ = 0.01;
    double grep_ori_dis_ = 1 * M_PI / 180;
    int grep_max_nbr_ = 100;
    double acc_limit_ = 1;
    bool limited_acc_ = true;

    toppra::Vector time_base_;
    toppra::Vector topp_gridpoints_;
    toppra::Vector topp_vsquared_;
    toppra::GeometricPathPtr ptr_topp_path;
    std::shared_ptr<toppra::parametrizer::ConstAccel> topp_algo_ = nullptr;
    bool use_grepper_ = true;

    kine::CarmAbstractKinematicsPtr ptr_kinematics_;

    std::vector<std::array<double, 3>> euler_xyz;
    std::vector<std::vector<double>> original_waypoints;
    std::vector<double> last_joint_pos;
    int current_interval = 0;

    carm::RobotState cur_joint_state_;

    double velocity_percent = 1;
    double iteration_cnt = 0;

    int current_tool_index = 0;
    int current_user_index = 0;
};