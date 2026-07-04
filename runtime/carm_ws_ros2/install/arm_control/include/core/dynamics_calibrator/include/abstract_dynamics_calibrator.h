
#pragma once

#include <array>

#include "dynamics_adaptor.h"
#include "interface/itool_user_interface.h"
#include "log_manager.h"
#include "param_config.h"
#include "types/carm_state_define.h"
#include "utilities/filter.h"

class AbstractDynamicsCalibrator {
public:
    std::string robot_name_;
    int arm_dof_;

    bool recording_ = false;
    carm::RobotState joint_state_;

    std::vector<std::vector<double>> q_mat_;
    std::vector<std::vector<double>> torq_mat_;
    std::vector<carm::RobotState> cache_state_;
    unsigned int idx_ = 0;

    carm::LowPassFilter lpf_pos_;
    carm::LowPassFilter lpf_vel_;
    carm::LowPassFilter lpf_acc_;
    carm::LowPassFilter lpf_torq_;

public:
    AbstractDynamicsCalibrator(const std::string robot_name) : robot_name_(robot_name) {
        arm_dof_ = param_global[robot_name]->dof;

        lpf_pos_ = carm::LowPassFilter(arm_dof_, 10, param_global.control_period);
        lpf_vel_ = carm::LowPassFilter(arm_dof_, 5, param_global.control_period);
        lpf_acc_ = carm::LowPassFilter(arm_dof_, 2, param_global.control_period);
        lpf_torq_ = carm::LowPassFilter(arm_dof_, 10, param_global.control_period);
    };
    ~AbstractDynamicsCalibrator() { minfo("abstract dynamics calibrator destory..."); };

    Eigen::MatrixXd pinv_eigen_based(Eigen::MatrixXd const& origin, const float er = 1e-6) {
        // 1. 进行 SVD 分解（使用 ThinU 和 ThinV 优化存储）
        Eigen::JacobiSVD<Eigen::MatrixXd> svd(origin, Eigen::ComputeThinU | Eigen::ComputeThinV);

        // 2. 获取奇异值向量
        Eigen::VectorXd singular_values = svd.singularValues();

        // 3. 处理奇异值：非零奇异值取倒数，小于阈值的视为零
        Eigen::VectorXd inv_singular_values(singular_values.size());
        for (int i = 0; i < singular_values.size(); ++i) {
            if (singular_values(i) > er) {
                inv_singular_values(i) = 1.0 / singular_values(i);
            } else {
                inv_singular_values(i) = 0.0;
            }
        }

        // 4. 构造伪逆矩阵：A† = V * Σ† * U^T
        return svd.matrixV() * inv_singular_values.asDiagonal() * svd.matrixU().transpose();
    };

    std::vector<std::vector<double>> loadCSV(std::string file_name) {
        std::ifstream inFile(file_name, std::ios::in);
        std::string lineStr;
        std::vector<std::vector<double>> data;
        while (getline(inFile, lineStr)) {
            // 打印整行字符串
            // cout << lineStr << endl;
            // 存成二维表结构
            std::stringstream ss(lineStr);
            std::string str;
            std::vector<double> lineArray;
            // 按照逗号分隔
            while (getline(ss, str, ',')) lineArray.push_back(atof(str.c_str()));
            data.push_back(lineArray);
        }

        return data;
    }

    std::string getRobotName() { return robot_name_; }
    /**
     * @brief 记录数据
     *
     * @param flag true 记录 false 清空
     * @param idx 数据点序号
     * @param joint_pos 关节角度
     */
    // virtual void recordCaliInfo(std::array<double, CARM_MAX_AXIS_NUM> joint_pos,
    //                             std::array<double, CARM_MAX_AXIS_NUM> joint_torq) = 0;

    /**
     * @brief 执行标定
     *
     */
    virtual void calibrate() = 0;

    virtual void calibratePayload(const int tool_index) = 0;

    // void recordStart() {
    //     minfo("start recording dynamics info...");
    //     recording_ = false;

    //     // std::array<double, CARM_MAX_AXIS_NUM> zeros;
    //     // zeros.fill(0);
    //     // q_mat_.fill(zeros);
    //     // torq_mat_.fill(zeros);
    //     // idx_ = 0;

    //     cache_state_.clear();

    //     recording_ = true;
    // };

    // void recordTerminate(const Json::Value& param) {
    //     if (!recording_) {
    //         return;
    //     }

    //     minfo("terminate recording dynamics info...");
    //     saveRecordData(param);
    //     recording_ = false;
    // };

    // void setJointState(const carm::RobotState& joint_state) {
    //     // if (recording_ && (idx_ < q_mat_.size())) {
    //     //     q_mat_[idx_] = joint_state.joint_pos;
    //     //     torq_mat_[idx_] = joint_state.joint_tau;
    //     //     idx_++;
    //     //     // minfo("------------ %d", idx_);
    //     // }
    //     // if(recording_ && (idx_ >= q_mat_.size())) recordTerminate();

    //     int state = getCurrentState();
    //     if (recording_ && state == 1 || state == 2 || state == 3) {
    //         // print_array("joint", joint_state.joint_pos, 6);
    //         // print_array("toq", joint_state.joint_tau, 6);
    //         cache_state_.push_back(joint_state);
    //         // minfo("%Ccache size %d", 255, cache_state_.size());
    //     }

    //     joint_state_ = joint_state;
    // };

    // void saveRecordData(const Json::Value& param) {
    //     // minfo("saveRecordData: idx_ = %d", idx_);
    //     // if (idx_ == 0) return;
    //     minfo("saveRecordData: cache_state_ size = %d", cache_state_.size());
    //     // std::string base_path = "/home/mikai/share_space/";
    //     std::string base_path = param_global.resource_path_ + "/execution_data/";
    //     // 如果存在手动输入的路径，则使用手动路径
    //     if (param.isMember("path")) base_path = param["path"].asString();
    //     std::string pos_file_name = base_path + "q_mat_data.csv";
    //     std::string torq_file_name = base_path + "torq_mat_data.csv";

    //     std::ofstream fout1(pos_file_name.c_str());
    //     if (fout1.fail()) {
    //         mwarn("打开文件失败--%s", pos_file_name.c_str());
    //     } else {
    //         for (int i = 0; i < cache_state_.size(); i++) {
    //             for (int j = 0; j < cache_state_[i].joint_pos.size(); j++)
    //                 fout1 << cache_state_[i].joint_pos[j] << ", ";
    //             fout1 << "\n";
    //         }
    //         fout1.close();
    //         minfo("save %s success", pos_file_name.c_str());
    //     }

    //     std::ofstream fout2(torq_file_name.c_str());
    //     if (fout2.fail()) {
    //         mwarn("打开文件失败--%s", torq_file_name.c_str());
    //     } else {
    //         for (int i = 0; i < cache_state_.size(); i++) {
    //             for (int j = 0; j < cache_state_[i].joint_tau.size(); j++)
    //                 fout2 << cache_state_[i].joint_tau[j] << ", ";
    //             fout2 << "\n";
    //         }
    //         fout2.close();
    //         minfo("save %s success", torq_file_name.c_str());
    //     }
    // }
};