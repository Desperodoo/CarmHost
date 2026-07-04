#pragma once

#include <jsoncpp/json/json.h>
#include <pwd.h>
#include <unistd.h>

#include <Eigen/Core>
#include <memory>
#include <mutex>
#include <string>
namespace carm {
#define MAX_COORDINATE_NUM 10
struct TransformDetail {
    std::array<double, 6> euler;
    std::array<double, 7> trans;
    Eigen::Matrix4d matrix;
    TransformDetail() { matrix = Eigen::Matrix4d::Identity(); }
};
struct CoordinatePos {
    std::string name;
    std::string type;
    std::array<double, 7> coord_pos;   // xyz坐标，xyz欧拉角
    Eigen::Matrix4d coord_matrix;      //坐标系矩阵
    Eigen::Matrix4d coord_matrix_inv;  //坐标系逆矩阵
    CoordinatePos() {
        name = "";
        coord_pos.fill(0);
        coord_matrix.setIdentity();
        coord_matrix_inv.setIdentity();
    }
};
/*
 * CoordinateParam: 坐标系笛卡尔点位，包含用户坐标系和工具坐标系
 */
struct CoordinateParam {
    std::vector<CoordinatePos> user_coordinate;
    std::vector<CoordinatePos> tool_coordinate;
};
struct ToppParams {
    bool grep_with_nbr = false;
    int grep_nbr = 100;

    bool grep_with_dis = false;
    double grep_dis = 0.01;

    bool limit_acc = false;
    double acc_limit = 1;
    bool pre_calculation = false;
};
struct ArcParams {
    bool posture_keep = false;  //圆弧姿态保持与半径夹角一致
};
struct MoveJParams {
    bool pre_calculation = false;
};
struct TrackingParams {
    int mode = 1;
    double slow_down_cyc = 5.0;
    int frequency_window_size = 5;
    double Kj = 0.33;
    double Kp = 0.33;
    double Ko = 0.33;
};
struct LineParams {
    bool manual_use_optimize = false;  //是否开启手动模式下movel指令优化
    bool accpet_part_traj = false;     //是否接受部分轨迹
    bool use_topp_optimize = false;    //是否使用优化后的movel指令
    double linear_inc = 0.05;          //单轴点动步进值
    double angular_inc = 0.05;         //单轴点动步进值
    bool pre_calculation = false;
    ToppParams op_params;
};
struct PayloadParam {
    std::array<double, 10> param;
    PayloadParam() { param.fill(0); }
};

struct PayloadParamSet {
    PayloadParam payload_param[MAX_COORDINATE_NUM + 1];
};
struct ArmParamter {
    std::string config_path;
    std::string coordinate_path;

    Json::Value config_json;
    Json::Value coordinate_json;

    std::string arm_name;
    std::string model_name;

    int dof;
    std::vector<double> dh_a;
    std::vector<double> dh_d;

    // 关节限位
    std::vector<double> limit_upper;
    std::vector<double> limit_lower;

    //关节偏置值
    std::vector<double> joint_offset;

    // 关节速度、加速度、jerk
    std::vector<double> joint_vel;
    std::vector<double> joint_acc;
    std::vector<double> joint_dec;
    std::vector<double> joint_jerk;

    // 误差值过大阈值
    std::vector<double> joint_difference_limit;
    std::vector<double> safe_location;

    // 关节标零容忍误差
    double joint_tolerance_error;

    // 关节速度放大系数
    double joint_vel_amp_factor = 1.01;

    // 力位混合模式下力矩的补偿
    std::vector<double> PF_compensation_margin;
    // 笛卡尔空间线速度、角速度
    double line_vel, line_acc, line_dec, line_jerk;
    double ori_vel = 0, ori_acc = 0, ori_dec = 0, ori_jerk = 0;

    // 关节类型
    std::vector<double> axis_type;

    // 关节方向
    std::vector<std::array<int, 3>> axis_direction;

    CoordinateParam coordinate_frame;

    Json::Value interpolate_params;

    int cache_point_size = 5;  //允许缓存机械臂控制点位最大数量， 自研臂使用

    ToppParams topp_params;
    LineParams line_params;
    ArcParams arc_params;
    MoveJParams movej_params;
    TrackingParams tracking_params;

    bool io_support = true;

    std::vector<int> is_slave_axis;

    std::string model_type = "sw";

    bool dynamic_support = true;

    bool use_kdl_kinematics = true;

    bool use_kdl_dynamics = true;

    // 动力学基参数集
    double gravity_acc[3];
    std::vector<double> dynamic_base_params;

    // 关节摩擦力参数
    std::vector<std::vector<double>> friction_params;
    // 夹爪摩擦力参数
    std::vector<double> gripper_friction_param;

    // 冗余力矩参数
    std::vector<double> redundancy_tau_threshold;
    double gripper_redundancy_tau_threshold = 0;
    double redundancy_tau_factor = 0;

    // 关节外力矩开关
    bool joint_external_tau_flag = true;
    // 笛卡尔外力
    std::vector<double> cart_external_force_threshold;

    // 负载参数
    PayloadParamSet payload_param_set;

    // torque constant
    std::vector<double> torque_offset_factor;

    // external force factor
    std::vector<double> external_force_estimation_factor;

    // 关节空间拖动
    int support_self_implemented_joint_drag = 0;
    std::vector<double> vel_dead_zone;
    std::vector<double> fric_coulomb_factor;
    std::vector<double> drag_jnt_vel_limit;
    std::vector<double> limit_torq_thre;
    std::vector<double> clamp_thre;

    // 动力学碰撞检测
    int support_self_implemented_dynamics_collision_check = 0;
    std::vector<double> low_vel_thre;
    std::vector<double> vel_add_on_thre;
    std::vector<double> low_acc_thre;
    std::vector<double> acc_add_on_thre;
    std::array<std::vector<double>, 3> collision_level;

    bool saveConfig(const Json::Value& config);
    bool load(const Json::Value& config);
    void setSlaveAxis(int index, int value);
    int init(int axis_dof);
    int loadConfig(const std::string& config_path);

    bool updateDynamicsConfig(const std::vector<std::string>& key_words,
                              const std::vector<double>& key_params);
};
class CarmParamConfig {
private:
    std::vector<std::shared_ptr<ArmParamter>> arm_param_;

public:
    int arm_number = 0;
    std::string motor_scenario;
    double control_period;
    double task_period = 0.04;
    double reduce_period = 0;

    std::string workspace_path;
    std::string install_path;
    std::string config_path;
    std::string source_path;
    std::string log_path;
    std::string resource_path;

    std::string user_name;
    std::string arm_control_version;
    double protection_voltage = 18.0;
    double rated_voltage = 23.0;

    int log_level;
    int per_log_size = 10;
    int total_log_size = 1024;

    int start_vmrss = 0;
    int last_vmrss = 0;

    double broadcast_rate = 0.02;

    Json::Value config_json;

public:
    bool updateCoordinate(int arm_index, int frame, int index, const std::array<double, 7>& data);
    bool updateCoordinateName(int arm_index, int frame, int index, const std::string& name);
    bool setAxisVelocity(int arm_index, int axis, double vel);
    bool setAxisAcceleration(int arm_index, int axis, double acc, double dec);
    bool setAxisJerk(int arm_index, int axis, double jerk);
    bool setCartesianVelocity(int arm_index, double vel);
    bool setCartesianAcceleration(int arm_index, double acc, double dec);
    bool setCartesianJerk(int arm_index, double jerk);
    bool setOrientationVelocity(int arm_index, double vel);
    bool setOrientationAcceleration(int arm_index, double acc, double dec);
    bool setOrientationJerk(int arm_index, double jerk);
    bool setLimitUpper(int arm_index, int axis, double value);
    bool setLimitLower(int arm_index, int axis, double value);
    int get_tool_coordinate_size(int arm_index);
    int get_user_coordinate_size(int arm_index);

public:
    CarmParamConfig() {
        struct passwd* pwd;
        uid_t userid;
        userid = getuid();
        pwd = getpwuid(userid);
        user_name = std::string(pwd->pw_name);
    }
    ~CarmParamConfig() {}

    static CarmParamConfig& getInstance() {
        static CarmParamConfig instance;
        return instance;
    }
    bool loadParam(const std::string& config_path);
    bool loadArmConfig();

    bool createRobot(int number);
    bool initRobot(int index, int axis_dof);
    void setControlPeriod(double period) { control_period = period; }

    std::vector<std::string> getArmNames() {
        std::vector<std::string> names;
        for (int i = 0; i < arm_number; i++) {
            names.push_back(arm_param_[i]->arm_name);
        }
        return names;
    }

    std::shared_ptr<ArmParamter> arm(int index) {
        if (index < arm_number) {
            return arm_param_[index];
        }
        return nullptr;
    }
    std::shared_ptr<ArmParamter> operator[](int index) {
        if (index < arm_number) {
            return arm_param_[index];
        }
        return nullptr;
    }
    std::shared_ptr<ArmParamter> operator[](const std::string& name) {
        for (int i = 0; i < arm_number; i++) {
            if (arm_param_[i]->arm_name == name) {
                return arm_param_[i];
            }
        }
        return nullptr;
    }
    int getArmIndex(const std::string& name) {
        for (int i = 0; i < arm_number; i++) {
            if (arm_param_[i]->arm_name == name) {
                return i;
            }
        }
        return -1;
    }

private:
    void coordinateTransform(int arm_index, int index, int frame);
    bool loadArmParam(const std::string& config_path, int index);
    bool loadArmCoordinate(const std::string& config_path, int index);
    bool loadMotionConfig(int index);
};
}  // namespace carm

#define param_global carm::CarmParamConfig::getInstance()

template <class ArrayType>
static void toControllerJointPos(int index, ArrayType& joint) {
    for (int i = 0; i < joint.size(); i++) {
        if (i >= param_global[index]->dof) {
            break;
        }
        joint[i] += param_global[index]->joint_offset[i];
    }
};
template <class ArrayType>
static void toExtraArmJointPos(int index, ArrayType& joint) {
    for (int i = 0; i < joint.size(); i++) {
        if (i >= param_global[index]->dof) {
            break;
        }
        joint[i] -= param_global[index]->joint_offset[i];
    }
};