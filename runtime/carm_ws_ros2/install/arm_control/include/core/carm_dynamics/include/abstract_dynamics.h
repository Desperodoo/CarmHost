#pragma once

#include <array>
#include <chrono>
#include <cmath>
#include <cstdbool>
#include <ctime>
#include <eigen3/Eigen/Dense>
#include <iostream>
#include <memory>
#include <vector>

#include "param_config.h"

namespace dynamics {

class AbstractDynamics {
public:
    AbstractDynamics(const std::string robot_name);
    virtual ~AbstractDynamics();

    std::string getRobotName() { return robot_name_; }
    /**
     * @brief 根据关节运动状态计算M/C/G/F矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    std::vector<Eigen::MatrixXd> computeMCGF(const Eigen::VectorXd& jnt_pos,
                                             const Eigen::VectorXd& jnt_vel,
                                             const Eigen::VectorXd& jnt_acc);

    /**
     * @brief 根据关节运动状态计算M/C/G/F矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    std::vector<Eigen::MatrixXd> computePayloadMCGF(const Eigen::VectorXd& jnt_pos,
                                                    const Eigen::VectorXd& jnt_vel,
                                                    const Eigen::VectorXd& jnt_acc,
                                                    int payload_idx);

    /**
     * @brief 根据关节运动状态计算G矩阵用于拖动
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual Eigen::MatrixXd calculateDragGravVec(const Eigen::VectorXd& jnt_pos,
                                                 const Eigen::VectorXd& jnt_vel,
                                                 const Eigen::VectorXd& jnt_acc);

    /**
     * @brief 根据关节运动状态计算F矩阵用于拖动
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual Eigen::MatrixXd calculateDragFricVec(const Eigen::VectorXd& jnt_pos,
                                                 const Eigen::VectorXd& jnt_vel,
                                                 const Eigen::VectorXd& jnt_acc,
                                                 const Eigen::VectorXd& jnt_vel_dead_zone,
                                                 const Eigen::VectorXd& fric_coulomb_factor);

    /**
     * @brief 根据关节运动状态计算G矩阵用于拖动
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual Eigen::MatrixXd calculatePayloadDragGravVec(const Eigen::VectorXd& jnt_pos,
                                                        const Eigen::VectorXd& jnt_vel,
                                                        const Eigen::VectorXd& jnt_acc,
                                                        int payload_idx);

    /**
     * @brief 根据关节运动状态计算关节力矩
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @param[out] jnt_torq_est, in N.m
     * @return
     */
    bool inverseDynamics(const Eigen::VectorXd& jnt_pos,
                         const Eigen::VectorXd& jnt_vel,
                         const Eigen::VectorXd& jnt_acc,
                         Eigen::VectorXd& jnt_torq_est);

    /**
     * @brief 获取M矩阵（仅从变量中拿值，不会进行值的更新）
     * @param[out] mass_mat_sys
     * @return
     */
    void getMassMat(Eigen::MatrixXd& mass_mat_sys);

    /**
     * @brief 获取C矩阵（仅从变量中拿值，不会进行值的更新）
     * @param[out] cent_mat_sys
     * @return
     */
    void getCentMat(Eigen::MatrixXd& cent_mat_sys);

    /**
     * @brief 获取G矩阵（仅从变量中拿值，不会进行值的更新）
     * @param[out] grav_vec_sys
     * @return
     */
    void getGravVec(Eigen::VectorXd& grav_vec_sys);

    /**
     * @brief 获取F矩阵（仅从变量中拿值，不会进行值的更新）
     * @param[out] fric_vec_sys
     * @return
     */
    void getFricVec(Eigen::VectorXd& fric_vec_sys);

    /**
     * @brief 设置动力学模型基参数集
     * @param[in] dynamic_base_params_sys
     * @return
     */
    virtual void setDynamicBaseParams(const std::vector<double>& dynamic_base_params_sys) = 0;

    /**
     * @brief 设置重力加速度向量（x,y,z）顺序
     * @param[in] gravity_acc_sys
     * @return
     */
    void setGravityAcc(const std::vector<double>& gravity_acc_sys);

    /**
     * @brief
     * @param[in] a mdh r
     * @param[in] d mdh d
     * @return
     */
    void setDHParam(const std::vector<double>& a, const std::vector<double>& d);

    /**
     * @brief 成员变量resize
     * @return
     */
    virtual void initializeParamsSize() = 0;

    /**
     * @brief 从dynamics.yaml文件中读取参数
     * @return
     */
    virtual void loadParams() = 0;

    /**
     * @brief 外力矩估计、碰撞检测、拖动算法被中断后重新调用前进行复位的接口
     *
     */
    virtual void reset();

    virtual Eigen::MatrixXd getOB(const std::vector<double>& joint_pos,
                                  const std::vector<double>& joint_vel,
                                  const std::vector<double>& joint_acc);

    virtual Eigen::MatrixXd getPayloadOB(const std::vector<double>& joint_pos,
                                         const std::vector<double>& joint_vel,
                                         const std::vector<double>& joint_acc);

protected:
    std::string robot_name_;
    int arm_dof_;

    Eigen::VectorXd dynamic_base_params_;
    Eigen::VectorXd gravity_acc_;
    Eigen::MatrixXd mass_mat_;
    Eigen::MatrixXd cent_mat_;
    Eigen::VectorXd grav_vec_;
    Eigen::VectorXd fric_vec_;

    Eigen::VectorXd payload_dynamic_params_;
    Eigen::MatrixXd payload_mass_mat_;
    Eigen::MatrixXd payload_cent_mat_;
    Eigen::VectorXd payload_grav_vec_;

    /**
     * @brief 动力学模型基参数集单个变量，方便M/C/G/F矩阵计算方法的实现
     *
     */
    double ZZR1_, FV1_, FS1_, XXR2_, XY2_, XZR2_, YZ2_, ZZR2_, MXR2_, MY2_, FV2_, FS2_, XXR3_, XY3_,
            XZ3_, YZ3_, ZZR3_, MX3_, MYR3_, FV3_, FS3_, XXR4_, XY4_, XZ4_, YZ4_, ZZR4_, MX4_, MYR4_,
            FV4_, FS4_, XXR5_, XY5_, XZ5_, YZ5_, ZZR5_, MX5_, MYR5_, FV5_, FS5_, XXR6_, XY6_, XZ6_,
            YZ6_, ZZ6_, MX6_, MY6_, FV6_, FS6_;

    Eigen::VectorXd dh_a_;
    Eigen::VectorXd dh_d_;

    /**
     * @brief 根据关节运动状态计算M矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateMassMat(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) = 0;

    /**
     * @brief 根据关节运动状态计算C矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateCentMat(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) = 0;

    /**
     * @brief 根据关节运动状态计算G矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateGravVec(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) = 0;

    /**
     * @brief 根据关节运动状态计算F矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateFricVec(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) = 0;

    /**
     * @brief 根据关节运动状态计算M矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculatePayloadMassMat(const Eigen::VectorXd& jnt_pos,
                                         const Eigen::VectorXd& jnt_vel,
                                         const Eigen::VectorXd& jnt_acc,
                                         int payload_idx);

    /**
     * @brief 根据关节运动状态计算C矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculatePayloadCentMat(const Eigen::VectorXd& jnt_pos,
                                         const Eigen::VectorXd& jnt_vel,
                                         const Eigen::VectorXd& jnt_acc,
                                         int payload_idx);

    /**
     * @brief 根据关节运动状态计算G矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculatePayloadGravVec(const Eigen::VectorXd& jnt_pos,
                                         const Eigen::VectorXd& jnt_vel,
                                         const Eigen::VectorXd& jnt_acc,
                                         int payload_idx);
};
};  // namespace dynamics
