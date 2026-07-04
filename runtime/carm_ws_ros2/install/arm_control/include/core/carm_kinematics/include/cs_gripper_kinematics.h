#pragma once
#include <memory>

#include "carm_tool_abstract_kinematics.h"
namespace kine {
// Crankshaft slider 曲轴滑块夹爪
class CSGripperKinematics : public CarmToolAbstractKinematics {
public:
    CSGripperKinematics(const std::string& arm_name);

    virtual ~CSGripperKinematics();

    virtual bool inverseKine(const std::vector<double>& cmd_pos,
                             const std::vector<double>& cmd_vel,
                             const std::vector<double>& cmd_tau,
                             std::vector<double>& motor_pos,
                             std::vector<double>& motor_vel,
                             std::vector<double>& motor_tau) override;

    virtual bool forwardKine(const std::vector<double>& motor_pos,
                             const std::vector<double>& motor_vel,
                             const std::vector<double>& motor_tau,
                             std::vector<double>& cmd_pos,
                             std::vector<double>& cmd_vel,
                             std::vector<double>& cmd_tau) override;

    virtual void loadKinematics(const Json::Value& kin) override;

private:
    /**
     * 余弦公式
     * 已知三角形的三边 a, b, c , 计算边 c 对应的夹角 angle_c
     */
    double compute_angle(double a, double b, double c) {
        double cosine = (a * a + b * b - c * c) / (2.0 * a * b);
        // 防止数值误差导致余弦值超出[-1, 1]范围
        cosine = std::max(std::min(cosine, 1.0), -1.0);
        return std::acos(cosine);
    }

    void gripper_inverse(const double& gap,
                         const double& force,
                         const double& actual_theta,
                         double& angle,
                         double& tau) {
        // 根据目标位置，计算目标角度
        double d = gap - bias_distance_;
        double hd = 0.5 * d;
        double a = compute_angle(gripper_radius_, hd, gripper_link_);
        angle = a - M_PI - bias_theta_;

        // 根据目标力矩和真实角度，计算力矩
        double theta = actual_theta + bias_theta_ + M_PI;
        tau = force / std::cos(M_PI_2 - theta);
        tau *= gripper_radius_;
    }

    void gripper_forward(const double& angle, const double& tau, double& gap, double& force) {
        // 根据当前角度，计算当前位置
        double theta = angle + bias_theta_ + M_PI;  // actual theta
        double sinR = std::sin(theta) * gripper_radius_;
        double hd = std::sqrt(gripper_link_ * gripper_link_ - sinR * sinR) +
                    std::cos(theta) * gripper_radius_;
        double d = 2.0 * hd;
        gap = d + bias_distance_;

        // 根据当前角度和力矩，计算实际力矩
        force = tau / gripper_radius_;
        force *= std::cos(M_PI_2 - theta);
    }

private:
    // double vel_ratio_ = 1000;  // (0-Max_tau) -> (0-10000) I_des = vel_ratio_ * Nm
    double gripper_radius_ = 0.022;  // 常量,连杆与电机的安装点到电机轴心距离( 单位: 米 )
    double gripper_link_ = 0.032;   // 常量,连杆长度( 单位: 米 )
    double bias_theta_ = -0.63863;  // 待标定量: 电机角度参考点( radians)
                                    // 默认闭合为0点，当闭合时，
    // 夹爪滑轨轴线与电机0点的夹角，右手坐标系
    double bias_distance_ = -0.023;  // 待标定量: 夹爪初始距离偏移量
                                     // 闭合的时候连接点之间的距离
    std::pair<double, double> global_limit_ = {0.0, 0.1};  // 夹爪距离范围( 单位: 米 )

    double last_pose_ = -1.0;
};
};  // namespace kine
