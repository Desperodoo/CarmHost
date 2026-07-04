/**
 * @file carm_abstract_kinematics.h
 * @author huangyujun (huangyujun@cvte.com)
 * @brief 工具运动学基类
 * @version 0.1
 * @date 2026-01-04
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

#include <Eigen/Core>
#include <Eigen/Dense>
#include <armadillo>
#include <array>
#include <fstream>
#include <iostream>
#include <memory>
#include <random>
#include <vector>

#include "param_config.h"
#include "types/carm_state_define.h"
#include "types/fsm_define.h"

namespace kine {
class CarmToolAbstractKinematics {
public:
    CarmToolAbstractKinematics(const std::string& tool_name);
    virtual ~CarmToolAbstractKinematics();

    // 禁止拷贝，强制使用智能指针
    CarmToolAbstractKinematics(const CarmToolAbstractKinematics&) = delete;
    CarmToolAbstractKinematics& operator=(const CarmToolAbstractKinematics&) = delete;

    // 允许移动
    CarmToolAbstractKinematics(CarmToolAbstractKinematics&&) noexcept = default;
    CarmToolAbstractKinematics& operator=(CarmToolAbstractKinematics&&) noexcept = default;

protected:
    virtual void loadKinematics(const Json::Value& kin) {}
    void onToolChanged(const std::string& tool_name);

    void checkLimit(std::vector<double>& motor_pos,
                    std::vector<double>& motor_vel,
                    std::vector<double>& motor_tau) {
        if (pos_limit_lower_.size() == motor_pos.size() &&
            pos_limit_upper_.size() == motor_pos.size()) {
            for (int i = 0; i < motor_pos.size(); ++i) {
                if (motor_pos[i] < pos_limit_lower_[i]) {
                    motor_pos[i] = pos_limit_lower_[i];
                } else if (motor_pos[i] > pos_limit_upper_[i]) {
                    motor_pos[i] = pos_limit_upper_[i];
                }
            }
        }
        if (vel_limit_.size() == motor_vel.size()) {
            for (int i = 0; i < motor_vel.size(); ++i) {
                if (motor_vel[i] < -vel_limit_[i]) {
                    motor_vel[i] = -vel_limit_[i];
                } else if (motor_vel[i] > vel_limit_[i]) {
                    motor_vel[i] = vel_limit_[i];
                }
            }
        }
        if (tau_limit_.size() == motor_tau.size()) {
            for (int i = 0; i < motor_tau.size(); ++i) {
                if (motor_tau[i] < -tau_limit_[i]) {
                    motor_tau[i] = -tau_limit_[i];
                } else if (motor_tau[i] > tau_limit_[i]) {
                    motor_tau[i] = tau_limit_[i];
                }
            }
        }
    }

public:
    virtual bool inverseKine(const std::vector<double>& cmd_pos,
                             const std::vector<double>& cmd_vel,
                             const std::vector<double>& cmd_tau,
                             std::vector<double>& motor_pos,
                             std::vector<double>& motor_vel,
                             std::vector<double>& motor_tau);

    virtual bool forwardKine(const std::vector<double>& motor_pos,
                             const std::vector<double>& motor_vel,
                             const std::vector<double>& motor_tau,
                             std::vector<double>& cmd_pos,
                             std::vector<double>& cmd_vel,
                             std::vector<double>& cmd_tau);

    /*############获取当前状态的##############*/
    void setCurrentMotor(const std::vector<double>& motor_pos,
                         const std::vector<double>& motor_vel,
                         const std::vector<double>& motor_tau,
                         carm::EndEffectorData& eeff) {
        std::lock_guard<std::mutex> lock(data_mtx_);
        if (dof_ == 0) return;
        current_data_ = eeff;

        if (motor_pos.size() == dof_)
            current_motor_pos_ = motor_pos;
        else
            current_motor_pos_.resize(dof_);

        if (motor_vel.size() == dof_)
            current_motor_vel_ = motor_vel;
        else
            current_motor_vel_.resize(dof_);

        if (motor_tau.size() == dof_)
            current_motor_tau_ = motor_tau;
        else
            current_motor_tau_.resize(dof_);

        forwardKine(current_motor_pos_,
                    current_motor_vel_,
                    current_motor_tau_,
                    current_data_.eeff_pos,
                    current_data_.eeff_vel,
                    current_data_.eeff_tau);
        eeff = current_data_;
    }

    void getCurrentMotor(std::vector<double>& motor_pos,
                         std::vector<double>& motor_vel,
                         std::vector<double>& motor_tau) {
        std::lock_guard<std::mutex> lock(data_mtx_);
        if (dof_ == 0) return;
        motor_pos = current_motor_pos_;
        motor_vel = current_motor_vel_;
        motor_tau = current_motor_tau_;
    }

    carm::EndEffectorData getCurrent() {
        std::lock_guard<std::mutex> lock(data_mtx_);
        return current_data_;
    }

    /*################设置目标点供给查看###################*/
    void setTarget(const carm::EndEffectorData& eeff,
                   std::vector<double>& motor_pos,
                   std::vector<double>& motor_vel,
                   std::vector<double>& motor_tau) {
        std::lock_guard<std::mutex> lock(data_mtx_);
        if (dof_ == 0) return;
        target_data_ = eeff;
        inverseKine(target_data_.eeff_pos,
                    target_data_.eeff_vel,
                    target_data_.eeff_tau,
                    motor_pos,
                    motor_vel,
                    motor_tau);
    }

    carm::EndEffectorData getTarget() {
        std::lock_guard<std::mutex> lock(data_mtx_);
        return target_data_;
    }

    carm_fsm::ServoMode getMotorMode() { return cur_motor_mode_; }
    void setMotorMode(const carm_fsm::ServoMode& md) { cur_motor_mode_ = md; }
    void resetMode() { cur_motor_mode_ = motor_mode_; }
    std::string getToolName() { return tool_name_; }
    int dof() { return dof_; }

protected:
    std::string tool_name_;

    carm_fsm::ServoMode motor_mode_ = carm_fsm::ServoMode::IDLE;
    carm_fsm::ServoMode cur_motor_mode_ = carm_fsm::ServoMode::IDLE;
    // 静态数据; 面向电机端，关节数量（注意：关节数量不一定等于输入的控制量，在monitor隔离开）
    int dof_;
    std::vector<double> pos_limit_lower_;
    std::vector<double> pos_limit_upper_;
    std::vector<double> vel_limit_;
    std::vector<double> tau_limit_;

    // 动态数据：注意获取后判断dof数量
    std::mutex data_mtx_;

    /*面向控制器端*/
    // 解算后的数据，控制的数量在current_data_
    carm::EndEffectorData current_data_;
    // 目标只做查看使用
    carm::EndEffectorData target_data_;

    /*面向电机端*/
    // 当前原始关节状态
    std::vector<double> current_motor_pos_;
    std::vector<double> current_motor_vel_;
    std::vector<double> current_motor_tau_;
};
typedef std::shared_ptr<CarmToolAbstractKinematics> CarmToolAbstractKinematicsPtr;
};  // namespace kine
