#pragma once

#include "log_manager.h"
#include "log_time.h"
#include "param_config.h"

struct RecordPathInfo {
    std::deque<double> time_step;
    std::deque<std::vector<double>> joint_pos;
    std::deque<std::vector<double>> joint_pos_cal;
    std::deque<std::vector<double>> joint_tau;
    std::deque<std::vector<double>> joint_tau_cal;

    std::string eeff_name;
    std::deque<std::vector<double>> eeff_pos;

    std::deque<std::vector<double>> joint_vel;
    std::deque<std::vector<double>> joint_acc;

    int record_time(double& time) {
        if (time_step.empty()) {
            time_step.push_back(0.0);
        } else {
            time_step.push_back((time_step.back() + time));
        }
        return time_step.size();
    }
    int record_pos(std::vector<double>& pos) {
        joint_pos.push_back(pos);
        return joint_pos.size();
    }
    int record_pos_cal(std::vector<double>& pos) {
        joint_pos_cal.push_back(pos);
        return joint_pos_cal.size();
    }
    int record_tau(std::vector<double>& tau) {
        joint_tau.push_back(tau);
        return joint_tau.size();
    }
    int record_tau_cal(std::vector<double>& tau_cal) {
        joint_tau_cal.push_back(tau_cal);
        return joint_tau_cal.size();
    }
    int record_vel(std::vector<double>& vel) {
        joint_vel.push_back(vel);
        return joint_vel.size();
    }
    int record_acc(std::vector<double>& acc) {
        joint_acc.push_back(acc);
        return joint_acc.size();
    }
    int record_eeff(std::vector<double>& pos) {
        eeff_pos.push_back(pos);
        return eeff_pos.size();
    }
    void set_eeff_name(std::string& name) { eeff_name = name; }
    void clear() {
        time_step.clear();
        joint_pos.clear();
        joint_tau.clear();
        joint_tau_cal.clear();
        joint_pos_cal.clear();
        joint_vel.clear();
        joint_acc.clear();
        eeff_pos.clear();
        eeff_name.clear();
    }
};

class CarmTrajectoryRecorder {
public:
    enum class StopAction { Cache = 0, Save_Json = 1, Save_CSV = 2, Save_Teach = 3, Discard };
    enum class StorageStatus { Standby = 0, Saving = 1, Recording };
    CarmTrajectoryRecorder(const int arm_index);
    ~CarmTrajectoryRecorder();

    /**
     * @brief startRecord
     *
     * @param record_flag
     * 0: 用于拖动示教，保存关节角
     * 1: 用于动力学参数辨识，保存关节角和力矩
     * 2: 用于检查动力学参数是否正确，保存计算力矩和反馈力矩
     * 3: 记录关节插补轨迹和反馈实际轨迹，用于验证轨迹跟随情况
     * @param t_step
     * @param angle_step
     * @return int
     */
    int startRecord(int record_flag, double t_step = 10, double angle_step = 1 * M_PI / 180);
    /**
     * @brief 记录关节轨迹，用于拖动示教和示教轨迹复现
     *
     * @param record_pos
     * @return int
     */
    int recordingPoints(std::vector<double> record_pos,
                        std::vector<double> eeff_pos,
                        std::string tool_name,
                        bool record_eeff = false);
    /**
     * @brief 记录关节轨迹和扭矩信息，用于动力学参数辨识和负载辨识
     *
     * @param record_pos
     * @param record_tau
     * @return int
     */
    int recordingPointsTau(std::vector<double> record_pos, std::vector<double> record_tau);
    /**
     * @brief 记录计算扭矩和反馈扭矩信息，用于验证动力学辨识准确性
     *
     * @param record_tau
     * @param record_tau_cal
     * @return int
     */
    int recordingAllInfo(std::vector<double> record_pos,
                         std::vector<double> record_vel,
                         std::vector<double> record_acc,
                         std::vector<double> record_tau,
                         std::vector<double> record_tau_cal);
    // int recordingTorque(std::vector<double> record_tau, std::vector<double> record_tau_cal);

    /**
     * @brief 记录关节插补轨迹和反馈实际轨迹，用于验证轨迹跟随情况
     *
     * @param record_pos_cal
     * @param record_pos
     * @return int
     */
    int recordingPosition(std::vector<double> record_pos_cal, std::vector<double> record_pos);
    /**
     * @brief 记录一个路径，自动复现
     *
     * @param file_name
     * @param mark_pose
     * @param is_joint_val
     * @return int
     */
    int readJsonFile(const std::string& file_path, Json::Value& root);
    int getWaypoints(const std::string name,
                     std::vector<std::vector<double>>& way_points,
                     std::vector<std::vector<double>>& eeffs,
                     std::string& tool_name,
                     double& time_step);
    Json::Value checkTrajector();
    std::string getDefaultFolder();

    int stopRecord(StopAction op, std::string file_name = "", const std::string& file_dir = "");

    int stopRecord() {
        StopAction op;
        switch (record_flag_) {
        case 0:
            op = StopAction::Save_Json;
            break;
        case 1:
        case 2:
        case 3:
            op = StopAction::Save_CSV;
            break;
        default:
            op = StopAction::Discard;
            break;
        }
        stopRecord(op);
        return 1;
    }

    void reset() {
        status_ = StorageStatus::Standby;
        record_path_.clear();
    }
    StorageStatus getStatus() { return status_; }

private:
    int arm_index_;
    std::string folder_dir = "";
    RecordPathInfo record_path_;
    int record_flag_ = -1;

    StorageStatus status_ = StorageStatus::Standby;
    double record_time_interval_ = 10;               // ms
    double record_angle_interval_ = 1 * M_PI / 180;  // rad
    std::vector<double> last_record_point_;
    std::vector<double> last_record_eeff_;
    std::vector<double> current_robot_pos_;
    std::vector<double> current_robot_vel_;
    std::vector<double> current_robot_tau_;
    std::vector<double> current_robot_tau_cal_;
    std::vector<double> current_robot_eeff_;

    log_time::TimerUnit duration_timer_;
};

class CarmTrajectoryRecorderManager {
private:
    CarmTrajectoryRecorderManager() {}
    ~CarmTrajectoryRecorderManager() {}

public:
    static CarmTrajectoryRecorderManager& getInstance() {
        static CarmTrajectoryRecorderManager r;
        return r;
    }
    void assignRecorder(const int arm_number) {
        recorders_.resize(arm_number);
        for (int i = 0; i < recorders_.size(); i++) {
            recorders_[i] = std::make_shared<CarmTrajectoryRecorder>(i);
        }
    }
    std::shared_ptr<CarmTrajectoryRecorder> getRecorder(int index) {
        if (index < recorders_.size()) {
            return recorders_[index];
        }
        return nullptr;
    }
    std::shared_ptr<CarmTrajectoryRecorder> operator[](int index) { return getRecorder(index); }

private:
    std::vector<std::shared_ptr<CarmTrajectoryRecorder>> recorders_;
};

#define traj_recorder_global CarmTrajectoryRecorderManager::getInstance()