/**
 * @file carm_state_define.h
 * @author nixiaowei@cvte.com
 * @brief
 * @version 0.1
 * @date 2024-05-13
 *
 * @copyright Copyright (c) 2024
 *
 */

#pragma once

// #include "macro_define.h"
#include <array>
#include <vector>

#include "log_manager.h"

namespace carm {
// 笛卡尔空间高阶参数
struct CartesianState {
    std::array<double, 7> pos;  // 四元素 要求w>0
    std::array<double, 6> vel;  // 角速度 q̇ = (1/2) * q ⊗ [0, ω_b]
    std::array<double, 6> acc;  // 角加速度
    std::array<double, 6> tau;  // 扭矩 τ = I * α + ω × (I * ω)

    CartesianState() { zero(); }

    CartesianState(const CartesianState& that) = default;
    CartesianState(CartesianState&& that) noexcept = default;

    CartesianState& operator=(const CartesianState& that) = default;
    CartesianState& operator=(CartesianState&& that) noexcept = default;

    void zero() {
        pos = {0, 0, 0, 0, 0, 0, 1};
        vel = {0, 0, 0, 0, 0, 0};
        acc = {0, 0, 0, 0, 0, 0};
        tau = {0, 0, 0, 0, 0, 0};
    }
};
// 关节空间高阶参数
struct RobotState {
    std::vector<double> joint_pos;
    std::vector<double> joint_vel;
    std::vector<double> joint_acc;
    std::vector<double> joint_tau;
    // Default constructor
    RobotState() = default;

    // Constructor with sizes for dof
    RobotState(int dof) : joint_pos(dof), joint_vel(dof), joint_acc(dof), joint_tau(dof) {}
    // Copy constructor
    RobotState(const RobotState& that) = default;

    // Move constructor
    RobotState(RobotState&& that) noexcept = default;

    // Copy assignment operator
    RobotState& operator=(const RobotState& that) = default;

    // Move assignment operator
    RobotState& operator=(RobotState&& that) noexcept = default;
    RobotState& copy(const RobotState& that) {
        // print_array("copy", that.joint_pos, that.joint_pos.size());
        if (joint_pos.size() != that.joint_pos.size()) {
            mwarn("joint size %d, that joint size %d", joint_pos.size(), that.joint_pos.size());
            return *this;
        }
        int dof = joint_pos.size();
        for (int i = 0; i < dof; i++) {
            joint_pos[i] = that.joint_pos[i];
            joint_vel[i] = that.joint_vel[i];
            joint_acc[i] = that.joint_acc[i];
            joint_tau[i] = that.joint_tau[i];
        }
        return *this;
    }
    void fill(double val) {
        std::fill(joint_pos.begin(), joint_pos.end(), val);
        std::fill(joint_vel.begin(), joint_vel.end(), val);
        std::fill(joint_acc.begin(), joint_acc.end(), val);
        std::fill(joint_tau.begin(), joint_tau.end(), val);
    }
};

struct EndEffectorData {
    // 基础信息
    int dof = 0;
    std::vector<double> eeff_pos;
    std::vector<double> eeff_vel;
    std::vector<double> eeff_tau;
    // 状态
    int8_t eeff_state;
    std::string err_str;
    bool is_connect = false;
    // 与臂规划联动
    bool eeff_linkage = false;

    // Default constructor
    EndEffectorData() = default;
    void resize(int d) {
        dof = d;
        eeff_pos.resize(dof);
        eeff_vel.resize(dof);
        eeff_tau.resize(dof);
    }
    // Copy constructor
    EndEffectorData(const EndEffectorData& that) = default;

    // Move constructor
    EndEffectorData(EndEffectorData&& that) noexcept = default;

    EndEffectorData& operator=(const EndEffectorData& that) = default;
    EndEffectorData& operator=(EndEffectorData&& that) noexcept = default;
};

/*
 *  PosInformation ： 详细点位信息，一个点， 包含工具用户号及点位
 */
struct PosInformation {
    bool is_effective = false;  // 是否有效
    bool is_cartesian = false;  // 是否为笛卡尔点
    int toolNbr = -1;           // 工具号
    int userNbr = -1;           // 用户号

    carm::RobotState joint;      // 关节位
    carm::CartesianState point;  // 空间位
    carm::EndEffectorData eeff;  // 夹爪工具

    // Default constructor
    PosInformation() = default;

    // Constructor with sizes for dof
    PosInformation(int dof) : joint(dof), point(), eeff() {}

    // Copy constructor
    PosInformation(const PosInformation& that) = default;

    // Move constructor
    PosInformation(PosInformation&& that) noexcept = default;

    // Copy assignment operator
    PosInformation& operator=(const PosInformation& that) = default;

    // Move assignment operator
    PosInformation& operator=(PosInformation&& that) noexcept = default;
};
}  // namespace carm