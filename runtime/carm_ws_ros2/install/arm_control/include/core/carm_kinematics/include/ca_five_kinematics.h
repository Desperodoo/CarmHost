#pragma once

#include "carm_abstract_kinematics.h"

namespace kine {
class CaFiveKinematics : public CarmAbstractKinematics {
public:
    CaFiveKinematics(const std::string& robot_name = "c5a");
    ~CaFiveKinematics() {}

    virtual bool forwardKine(const std::vector<double>& jnt_value,
                             Eigen::Matrix4d& cart_pose) override;

    virtual bool inverseKine(const Eigen::Matrix4d& cart_pose,
                             const std::vector<double>& ref_joint,
                             std::vector<double>& jnt_value) override;
};
}  // namespace kine