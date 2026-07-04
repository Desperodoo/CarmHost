/**
 * @file carm_abstract_kinematics.h
 * @author mikai (mikai@cvte.com)
 * @brief 运动学基类
 * @version 0.1
 * @date 2025-04-12
 *
 * @copyright Copyright (c) 2025
 *
 */
#pragma once

#include <urdf_model/model.h>
#include <urdf_parser/urdf_parser.h>

#include <Eigen/Core>
#include <Eigen/Dense>
#include <armadillo>
#include <array>
#include <fstream>
#include <iostream>
#include <kdl/chaindynparam.hpp>  // 动力学计算类
#include <kdl/chainfksolver.hpp>
#include <kdl/chainjnttojacsolver.hpp>
#include <kdl/jacobian.hpp>
#include <kdl/jntarray.hpp>
#include <kdl_parser/kdl_parser.hpp>
#include <memory>
#include <random>
#include <trac_ik/trac_ik.hpp>
#include <vector>

#include "param_config.h"

namespace kine {
class CarmAbstractKinematics {
public:
    CarmAbstractKinematics(const std::string& robot_name);

    virtual ~CarmAbstractKinematics();

    // 必须继承的接口
    virtual bool forwardKine(const std::vector<double>& jnt_value, Eigen::Matrix4d& cart_pose) = 0;

    virtual bool inverseKine(const Eigen::Matrix4d& cart_pose,
                             const std::vector<double>& ref_joint,
                             std::vector<double>& jnt_value) = 0;

public:
    // 已实现，不需要继承的接口
    std::string getRobotName() { return robot_name_; }
    int dof() { return dof_; }

    /*################运动学###############*/
    virtual bool forwardKineKdl(const std::vector<double>& jnt_value, Eigen::Matrix4d& cart_pose);
    virtual bool forwardKine(int tool_index,
                             int user_index,
                             const std::vector<double>& jnt_value,
                             Eigen::Matrix4d& cart_pose);

    virtual bool inverseKineKdl(const Eigen::Matrix4d& cart_pose,
                                const std::vector<double>& ref_joint,
                                std::vector<double>& jnt_value);
    virtual bool inverseKine(int tool_index,
                             int user_index,
                             const Eigen::Matrix4d& cart_pose,
                             const std::vector<double>& ref_joint,
                             std::vector<double>& jnt_value);
    /*###############KDL动力学##############*/
    virtual bool computeFricForce(const std::vector<double>& jnt_vel,
                                  const std::vector<double>& jnt_tau,
                                  std::vector<double>& fric_force);
    /**
     * @brief 根据关节运动状态直接由URDF计算M/C/G矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual bool computeMCGForce(const std::vector<double>& jnt_pos,
                                 const std::vector<double>& jnt_vel,
                                 const std::vector<double>& jnt_acc,
                                 std::vector<double>& mcg_force);
    /**
     * @brief 根据关节运动状态直接由URDF计算M/C/G矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual bool computeMCGForce(const std::vector<double>& jnt_pos,
                                 const std::vector<double>& jnt_vel,
                                 const std::vector<double>& jnt_acc,
                                 std::vector<double>& m_force,
                                 std::vector<double>& c_force,
                                 std::vector<double>& g_force);

    bool computeGForce(const std::vector<double>& jnt_pos, std::vector<double>& g_force);

    virtual bool computeJacobian(const std::vector<double>& jnt_pos, Eigen::MatrixXd& J);

    /*####################工具位姿转换###############*/
    bool addToolCoordinate(int tool_index, Eigen::Matrix4d& mat);
    bool addUserCoordinate(int user_index, Eigen::Matrix4d& mat);

    const carm::CoordinateParam& getCoordParam() { return coord_param_; }

    bool checkJointRange(const std::vector<double>& jnt_value) {
        for (int i = 0; i < jnt_value.size(); ++i) {
            if (jnt_value[i] < limit_lower_[i] || jnt_value[i] > limit_upper_[i]) {
                return false;
            }
        }
        return true;
    }
    void enforceJointRange(std::vector<double>& jnt_value) {
        for (int i = 0; i < dof_; ++i) {
            while (jnt_value[i] < limit_lower_[i]) {
                jnt_value[i] = jnt_value[i] + 2 * M_PI;
            }
            while (jnt_value[i] > limit_upper_[i]) {
                jnt_value[i] = jnt_value[i] - 2 * M_PI;
            }
        }
    }

    Eigen::Matrix4d eulerToMatrix(const std::vector<double>& euler_pose);
    Eigen::Matrix4d eulerToMatrix(const std::array<double, 6>& euler_pose);

    void matrixToEuler(Eigen::Matrix4d matrix_pose, std::vector<double>& euler_pose);
    void matrixToEuler(Eigen::Matrix4d matrix_pose, std::array<double, 6>& euler_pose);

    Eigen::Matrix4d quatToMatrix(const std::vector<double>& quat_pose);
    Eigen::Matrix4d quatToMatrix(const std::array<double, 7>& quat_pose);

    void matrixToQuat(Eigen::Matrix4d matrix_pose, std::vector<double>& quat_pose);
    void matrixToQuat(Eigen::Matrix4d matrix_pose, std::array<double, 7>& quat_pose);

    void onToolChanged(int tool_index);

protected:
    void loadKinematics(const std::string& robot_name);
    Eigen::Matrix4d getInversePoseMatrix(Eigen::Matrix4d matrix_pose);
    int getChain(KDL::Chain& chain,
                 const std::string& URDF_path,
                 const std::string& base_link,
                 const std::string& tip_link);

protected:
    int arm_index_;
    std::string robot_name_;
    int dof_;

    std::vector<double> limit_lower_;
    std::vector<double> limit_upper_;

    std::vector<double> dh_a_;
    std::vector<double> dh_d_;

    carm::CoordinateParam coord_param_;

    KDL::Chain chain_;
    KDL::Tree tree_;
    urdf::ModelInterfaceSharedPtr robot_model_ptr_;
    std::shared_ptr<trac_ik::TRAC_IK> ik_solver_ptr_;
    std::shared_ptr<KDL::ChainFkSolverPos_recursive> fk_solver_ptr_;
    std::shared_ptr<KDL::ChainDynParam> dyn_param_ptr_;
    std::shared_ptr<KDL::ChainJntToJacSolver> jac_solver_ptr_;
};
typedef std::shared_ptr<CarmAbstractKinematics> CarmAbstractKinematicsPtr;
};  // namespace kine
