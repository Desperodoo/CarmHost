#pragma once

#include "carm_abstract_kinematics.h"

namespace kine {
class CaFourKinematics : public CarmAbstractKinematics {
public:
    CaFourKinematics(const std::string& robot_name = "c4a");
    ~CaFourKinematics() {}

    virtual bool forwardKine(const std::vector<double>& jnt_value,
                             Eigen::Matrix4d& cart_pose) override;

    virtual bool inverseKine(const Eigen::Matrix4d& cart_pose,
                             const std::vector<double>& ref_joint,
                             std::vector<double>& jnt_value) override;
};
}  // namespace kine