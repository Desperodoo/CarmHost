
#pragma once

#include "carm_abstract_kinematics.h"
#include "carm_interpolator_abstract.h"

class TrackingInterpolator : public InterpolatorAbstract {
public:
    TrackingInterpolator();
    ~TrackingInterpolator();
    virtual InterpolatorState init(MotionCommand& cmd) override;

    virtual InterpolatorState runOnline(carm::PosInformation& interpolatePos) override;
    virtual void reset() override;

private:
    virtual void initialize();
    /**
     * @brief 计算零空间
     * @param[in] A 矩阵
     * @param[in] tol 秩是0的阈值
     * @return nullspace 零空间的向量
     */
    Eigen::MatrixXd nullspace(const Eigen::MatrixXd& A, double tol = 1e-5);

    /**
     * @brief SVD求伪逆，支持阻尼最小二乘法---σ_i / (σ_i² + λ²(1 - e^{-σ_i²/α²}))
     * @param[in] J 雅可比矩阵
     * @param[out] J_pinv 雅可比伪逆
     * @param[in] max_lambda 最大阻尼系数
     * @param[in] abs_singular 完全奇异阈值
     * @param[in] near_singular 奇异过渡阈值
     * @return
     */
    void pseudoInverse(const Eigen::MatrixXd& J,
                       Eigen::MatrixXd& J_pinv,
                       double max_lambda = 0.01,
                       double abs_singular = 1e-5,
                       double near_singular = 1e-2);

    /**
     * @brief 零空间梯度优化---θ˙ = J^+x˙ + (I−J^+J)θ˙0
     * @param[in] J 雅可比矩阵
     * @param[in] grad_h 优化的梯度方向
     * @param[out] opt_results 优化结果：(I−J^+J)θ˙0
     * @param[in] alpha 优化步长
     * @return
     */
    void computeJacobiNullSpaceOpt(const Eigen::MatrixXd& J,
                                   const Eigen::VectorXd& grad_h,
                                   Eigen::VectorXd& opt_results,
                                   double alpha = 1.0);

    /**
     * @brief 根据关节运动状态直接由URDF互相转化关节速度和法兰速度(空间,轴角（rx, ry, rz, angle）)
     * @param[in] jnt_pos rad
     * @param[in] jnt_vel rad/s
     * @param[in] cart_vel m/s (r,a)/s
     * @param[in] grad_opt 优化的梯度
     * @param[in] alpha 优化步长
     * @return
     */
    bool forwardDifferentialKinematics(const Eigen::MatrixXd& J,
                                       const std::vector<double>& jnt_vel,
                                       std::array<double, 6>& axis_twist);

    bool inverseDifferentialKinematics(const Eigen::MatrixXd& J,
                                       const std::array<double, 6>& axis_twist,
                                       std::vector<double>& jnt_vel,
                                       const std::vector<double>& grad_opt = {},
                                       double alpha = 0);

private:
    enum TrackingMode {
        JOINT,    // 关节空间的速度控制
        JACOBIAN  // 雅可比速度控制
    };
    // 思路：关节PD，简单的将低频率输入，跟踪插值到高频
    TrackingMode mode_ = JACOBIAN;
    // 频率估计
    std::vector<double> frequency_;
    double slow_down_cyc_ = 5;
    int frequency_window_size_ = 5;

    // 參數
    double Kj_ = 0.33;
    double Kp_ = 0.33;
    double Ko_ = 0.33;

    carm::PosInformation target_pose_;  // 当前目标点(包含目标速度，没有则按照时间求)
    carm::PosInformation last_pose_;  // 上次目标点

    // 限幅
    std::vector<double> max_vel_;
    std::vector<double> max_acc_;
    std::vector<double> max_jerk_;

    std::mutex pose_mutex_;
    int current_tool_index = 0;
    int current_user_index = 0;
};