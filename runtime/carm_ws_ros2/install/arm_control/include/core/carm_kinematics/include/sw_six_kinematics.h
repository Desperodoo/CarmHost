#pragma once
#include <memory>

#include "carm_abstract_kinematics.h"
namespace kine {
// SphericalWrist 常见工业六轴球型腕机器人
class SwSixKinematics : public CarmAbstractKinematics {
public:
    SwSixKinematics(const std::string& arm_name);

    virtual ~SwSixKinematics();

    virtual bool forwardKine(const std::vector<double>& jnt_value,
                             Eigen::Matrix4d& cart_pose) override;

    virtual bool inverseKine(const Eigen::Matrix4d& cart_pose,
                             const std::vector<double>& ref_joint,
                             std::vector<double>& jnt_value) override;

private:
    bool invKine(const Eigen::Matrix4d& cart_pose,
                 const std::vector<double>& ref_joint,
                 std::vector<std::vector<double>>& vector_joints);

private:
    double tiny_err_ = 1e-7;
};
};  // namespace kine
