
#pragma once

#include <ruckig/input_parameter.hpp>
#include <ruckig/ruckig.hpp>

#include "carm_interpolator_abstract.h"
#include "param_config.h"

class RuckigInterpolator : public InterpolatorAbstract {
public:
    RuckigInterpolator(int index, double control_period);
    ~RuckigInterpolator();

    virtual InterpolatorState init(MotionCommand& cmd) override;
    virtual InterpolatorState runOnline(carm::PosInformation& interpolatePos) override;
    virtual void setExtraProperty(const Json::Value& params) override;
    virtual void reset() override;

private:
    virtual void initialize() override;

private:
    ruckig::Ruckig<0> ruckig_algo_;
    ruckig::InputParameter<0> ruckig_input_;
    ruckig::OutputParameter<0> ruckig_output_;

    carm::RobotState cur_joint_state_;

    bool is_same_point_ = false;
};