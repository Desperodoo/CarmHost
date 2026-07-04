#pragma once
#include <Eigen/Dense>
#include <array>
#include <memory>

#include "dynamics_adaptor.h"
#include "interface/debug_interface.h"
#include "interface/itool_user_interface.h"
#include "log_manager.h"
#include "param_config.h"
#include "types/carm_state_define.h"
#include "utilities/filter.h"

struct CollisionDetection {
    bool enable_ = false;
    int sensitivity_level_ = 0;

    /** \brief 估算外力矩 */
    Eigen::VectorXd external_torque_;

    /** \brief 使用sdof滤波后的估计外力矩 */
    Eigen::VectorXd external_torque_sdof_;

    /** \brief 滤波后的外力矩估计值 */
    Eigen::VectorXd external_torque_filted_;

    Eigen::VectorXd joint_vel_;

    Eigen::VectorXd joint_acc_;

    /** \brief 碰撞状态标记。碰撞为true，无碰撞为false。 */
    std::vector<bool> collision_detection_flag_;

    /** \brief
     * 不应期长度。当关节速度小于某阈值时进入不应期，不应期的碰撞检测阈值为静态阈值+额外调整量 */
    std::vector<int> refractory_cnt_;

    std::vector<int> refractory_cnt_acc_;

    void init(int arm_dof) {
        external_torque_.resize(arm_dof);
        external_torque_filted_.resize(arm_dof);
        external_torque_sdof_.resize(arm_dof);
        joint_vel_.resize(arm_dof);
        joint_acc_.resize(arm_dof);

        collision_detection_flag_.resize(arm_dof, false);
        refractory_cnt_.resize(arm_dof, 0);
        refractory_cnt_acc_.resize(arm_dof, 0);
    }

    void reset() {
        external_torque_.setZero();
        external_torque_filted_.setZero();
        external_torque_sdof_.setZero();
        joint_vel_.setZero();
        joint_acc_.setZero();

        collision_detection_flag_.assign(collision_detection_flag_.size(), false);
        refractory_cnt_.assign(refractory_cnt_.size(), 0);
        refractory_cnt_acc_.assign(refractory_cnt_acc_.size(), 0);
    }
};

class DynamicCollisionDetector : public iToolEvent, public carm::iDebugger {
public:
    DynamicCollisionDetector(int arm_index) {
        minfo("DynamicCollisionDetector construct...");
        arm_index_ = arm_index;
        arm_dof_ = param_global[arm_index]->dof;

        collision_detection_data_.init(arm_dof_);

        lpf_ex_torq_ = carm::LowPassFilter(arm_dof_, 10, param_global.control_period);
        lpf_pos_ = carm::LowPassFilter(arm_dof_, 5, param_global.control_period);
        lpf_vel_ = carm::LowPassFilter(arm_dof_, 5, param_global.control_period);
        lpf_acc_ = carm::LowPassFilter(arm_dof_, 5, param_global.control_period);
        lpf_torq_ = carm::LowPassFilter(arm_dof_, 5, param_global.control_period);
        rmsf_ = carm::RMSFilter(5, arm_dof_);

        for (size_t i = 0; i < arm_dof_; i++) {
            sdof_ext_torq_ptr_.push_back(
                    std::make_shared<carm::StandardDeviationOutlierFilter>(20, 2.5));
        }

        static_thre_.resize(arm_dof_, 3);
        collision_thre_.resize(arm_dof_);

        jnt_pos_.resize(arm_dof_, 1);
        jnt_vel_.resize(arm_dof_, 1);
        jnt_acc_.resize(arm_dof_, 1);
        jnt_torq_.resize(arm_dof_, 1);

        jnt_pos_last_.resize(arm_dof_, 1);
        jnt_vel_last_.resize(arm_dof_, 1);
        jnt_vel_act_last_.resize(arm_dof_, 1);

        for (size_t i = 0; i < arm_dof_; i++) {
            static_thre_(i, 0) = param_global[arm_index]->collision_level[0][i];
            static_thre_(i, 1) = param_global[arm_index]->collision_level[1][i];
            static_thre_(i, 2) = param_global[arm_index]->collision_level[2][i];
        }

        ptr_dynamics_ = dynamics_adaptor_global[arm_index];

        setCollisionConfig(false, 2);

        debug_manager_global.attachListener(this);

        tool_manager_global.attachToolEventListener(this);

        minfo("DynamicCollisionDetector construct finish");
    }
    ~DynamicCollisionDetector(){};

    void reset() {
        rmsf_.reset();
        lpf_ex_torq_.reset();
        lpf_pos_.reset();
        lpf_vel_.reset();
        lpf_acc_.reset();
        lpf_torq_.reset();

        for (size_t i = 0; i < sdof_ext_torq_ptr_.size(); i++) {
            sdof_ext_torq_ptr_[i]->reset();
        }

        collision_detection_data_.reset();

        result_ = false;
        init_ = true;
        // force_tele_operation = false;
    }

    void doCollisionCheckShell();
    /**
     * @brief 获取碰撞检测结果
     *
     * @return true 检出碰撞
     * @return false 未检出碰撞
     */
    bool getResult();

    void setActRobotState(const carm::RobotState& joint_state);
    /**
     * @brief 设置碰撞检测配置
     *
     * @param enable_flag 开启或关闭
     * @param sensitivity_level 灵敏度等级
     */
    void setCollisionConfig(bool enable_flag, int sensitivity_level);

    bool getCollisionDetectionEnableFlag() { return collision_detection_data_.enable_; }

    int getCollisionDetectionSenLevel() { return collision_detection_data_.sensitivity_level_; }

    /**
     * @brief Set the Traj Record object
     *
     * @param traj_record_flag
     * 0: 用于拖动示教，保存关节角
     * 1: 用于动力学参数辨识，保存关节角和力矩
     * 2: 用于检查动力学参数是否正确，保存计算力矩和反馈力矩
     */
    void setTrajRecord(int traj_record_flag) { traj_record_flag_ = traj_record_flag; }

    virtual void onToolChanged(int index, int tool_index) override;

    void getOutputExternalTau(std::vector<double>& joint_external_tau);

    void computeCartesianForce(const std::vector<double>& jnt_pos,
                               std::vector<double>& cart_external_force);

    bool computeJacobianTransInv(const std::vector<double>& jnt_pos, Eigen::MatrixXd& J_T_inv);

private:
    bool doCollisionCheck(const Eigen::VectorXd& jnt_pos,
                          const Eigen::VectorXd& jnt_vel,
                          const Eigen::VectorXd& jnt_acc,
                          const Eigen::VectorXd& jnt_torq);

    void computeCollisionDetectionFlag();

private:
    int arm_index_;
    int arm_dof_;
    bool result_ = false;

    std::shared_ptr<dynamics::AbstractDynamics> ptr_dynamics_ = nullptr;

    CollisionDetection collision_detection_data_;
    std::vector<double> collision_thre_;

    Eigen::VectorXd jnt_pos_;
    Eigen::VectorXd jnt_vel_;
    Eigen::VectorXd jnt_acc_;
    Eigen::VectorXd jnt_torq_;

    Eigen::VectorXd jnt_pos_last_;
    Eigen::VectorXd jnt_vel_last_;
    Eigen::VectorXd jnt_vel_act_last_;

    /** \brief 处理外力矩估计值的低通滤波器 */
    carm::LowPassFilter lpf_ex_torq_;

    /** \brief 处理外力矩估计值的RMS滤波器 */
    carm::RMSFilter rmsf_;

    carm::LowPassFilter lpf_pos_;
    carm::LowPassFilter lpf_vel_;
    carm::LowPassFilter lpf_acc_;
    carm::LowPassFilter lpf_torq_;

    // 带方向的外力
    Eigen::VectorXd external_torque_filted_;

    std::vector<std::shared_ptr<carm::StandardDeviationOutlierFilter>> sdof_ext_torq_ptr_;

    /** \brief 碰撞检测静态阈值，列对应不同等级，行对应关节 */
    Eigen::MatrixXd static_thre_;

    bool init_ = true;

    carm::RobotState act_robot_state_;

    int tool_idx_ = 0;
    int traj_record_flag_;
};

class DynamicCollisionDetectorManager {
private:
    DynamicCollisionDetectorManager() {}
    ~DynamicCollisionDetectorManager() {}

public:
    static DynamicCollisionDetectorManager& getInstance() {
        static DynamicCollisionDetectorManager r;
        return r;
    }
    void assignCollisionDetector(const int arm_number) {
        collision_detectors_list_.resize(arm_number);
        for (int i = 0; i < arm_number; i++) {
            collision_detectors_list_[i] = std::make_shared<DynamicCollisionDetector>(i);
        }
    }
    std::shared_ptr<DynamicCollisionDetector> getCollisionDetector(int index) {
        if (index < collision_detectors_list_.size()) {
            return collision_detectors_list_[index];
        }
        return nullptr;
    }
    std::shared_ptr<DynamicCollisionDetector> operator[](int index) {
        return getCollisionDetector(index);
    }

    void setActRobotState(int index, const carm::RobotState& joint_state) {
        if (index < collision_detectors_list_.size()) {
            collision_detectors_list_[index]->setActRobotState(joint_state);
        }
    }

private:
    std::vector<std::shared_ptr<DynamicCollisionDetector>> collision_detectors_list_;
};

#define dynamic_collision_detector_manage_global DynamicCollisionDetectorManager::getInstance()