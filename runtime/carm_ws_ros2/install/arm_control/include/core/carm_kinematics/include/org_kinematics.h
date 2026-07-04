#pragma once

#include "carm_abstract_kinematics.h"

namespace kine {
class OrgKinematics : public CarmAbstractKinematics {
public:
    OrgKinematics(const std::string& robot_name = "non") : CarmAbstractKinematics(robot_name) {}
    ~OrgKinematics() {}

    virtual bool forwardKine(const std::vector<double>& jnt_value, Eigen::Matrix4d& cart_pose) {
        return false;
    }

    virtual bool inverseKine(const Eigen::Matrix4d& cart_pose,
                             const std::vector<double>& ref_joint,
                             std::vector<double>& jnt_value) {
        return false;
    }
};
}  // namespace kine