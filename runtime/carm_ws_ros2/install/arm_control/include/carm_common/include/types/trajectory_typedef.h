/**
 * @file trajectory_typedef.h
 * @author hanmingjun (hanmingjun@cvte.com)
 * @brief
 * @version 0.1
 * @date 2021-05-17
 *
 * @copyright Copyright (c) 2021
 *
 */

#pragma once

#include "macro_define.h"
#define __USE_MATH_DEFINES  //使用M_PI等内置变量
#include <jsoncpp/json/json.h>
#include <string.h>

#include <cmath>

#include "carm_state_define.h"
#include "log_manager.h"

#define CARM_EPS 1e-12
#define EPS8 1e-8
#define EPS10 1e-10
#define EPS6 1e-6
#define EPS7 1e-7

// using namespace carm;

/*
 * MotionState: 插补器状态
 * STANDBY：初始化状态，开机和复位后进入该状态
 * MOVING：插补出点状态，明确有计算插补出点时才进入该状态
 * PAUSING：暂停插补出点状态，仅从 MOVING进入 PAUSING
 * STOP：预设为机器人运动停止状态，未使用，考虑与 STANDBY是否重复
 */
enum MotionState { MOTION_STANDBY = 0, MOTION_MOVING, MOTION_PAUSING, MOTION_PAUSED };

/*
 * RobotMotionMode: 机器人运动模式
 * MANUAL_MODE：手动模式
 * AUTO_MODE：自动运行脚本模式
 * REMOTE_MODE：远程模式，未使用，考虑外部IO启动
 */
enum RobotMotionMode { MANUAL_MODE = 0, AUTO_MODE, REMOTE_MODE };
/*
 * MotionType: 运动指令类型
 * NON_MOTION：未设置类型
 * MOVJ：关节指令
 * MOVL：直线指令
 * MOVC：圆弧指令
 * MOVT：自主避障规划指令
 * PVT: 位置速度时间模式
 */
enum MotionType { NON_MOTION = 0, MOVJ = 1, MOVL = 2, MOVC = 3, MOVT = 4, PVT = 5 };
/*
 * PathType: 运动路径类型
 * PATH_NONE：未设置路径类型
 * JOINT：关节路径
 * LINE：直线路径
 * ARC：圆弧路径
 * BEZIER：贝塞尔路径，一般用于平滑过渡
 * BSPLINE：暂时未使用
 */
enum PathType { PATH_NONE = 0, JOINT = 1, LINE = 2, ARC = 3, BEZIER = 4, BSPLINE = 5, TOPP = 6 };
struct PathTypeText {
    char typeName[7][64] = {"PATH_NONE", "JOINT", "LINE", "ARC", "BEZIER", "BSPLINE", "TOPP"};
};
struct MotionTypeText {
    char typeName[7][64] = {"NON_MOTION", "MOVJ", "MOVL", "MOVC", "MOVT"};
};

struct PlannerTypeText {
    char typeName[7][64] = {"chomp",
                            "geometric::RRT",
                            "geometric::RRTConnect",
                            "geometric::RRTstar"};
};
/*
 * AxisType: 轴运动类型
 * ROTATE：旋转轴
 * TRANSLATE：直线轴
 */
enum AxisType { ROTATE = 0, TRANSLATE };

////////////////////////////////////////////////////////////////
//////////////////机器人相关配置参数//////以下///////////
/*
 * RobotConfigParam: 机器人相关参数，用于运动规划及插补
 */
struct RobotConfigParam {
    double period = 0.001;                 // 插补周期，当前为1ms
    int dof = 0;                           // 机器人关节数
    std::vector<AxisType> axis_type;       // 各个关节轴属性，旋转或移动
    std::vector<double> joint_vel;         // 关节轴最大速度
    std::vector<double> joint_acc;         // 关节轴最大加速度
    std::vector<double> joint_dec;         // 关节轴最大减速度
    std::vector<double> joint_jerk;        // 关节轴最大加加速度
    double line_vel = 0;                   // 笛卡尔空间最大线速度
    double line_acc = 0;                   // 笛卡尔空间最大线加速度
    double line_dec = 0;                   // 笛卡尔空间最大线减速度
    double line_jerk = 0;                  // 笛卡尔空间最大线加加速度
    double ori_vel = 0;                    // 笛卡尔姿态空间最大角速度
    double ori_acc = 0;                    // 笛卡尔姿态空间最大角加速度
    double ori_dec = 0;                    // 笛卡尔姿态空间最大角减速度
    double ori_jerk = 0;                   // 笛卡尔姿态空间最大角加加速度
    double joint_vel_amp_factor = 1;       // 关节速度放大系数
    std::vector<double> axis_limit_lower;  // 关节轴下限位
    std::vector<double> axis_limit_upper;  // 关节轴上限位

    RobotConfigParam() = default;

    explicit RobotConfigParam(int dof_size)
            : dof(dof_size),
              axis_type(dof_size, AxisType::ROTATE),
              joint_vel(dof_size, 0),
              joint_acc(dof_size, 0),
              joint_dec(dof_size, 0),
              joint_jerk(dof_size, 0),
              axis_limit_lower(dof_size, 0),
              axis_limit_upper(dof_size, 0) {}

    // Default copy/move constructors and assignment operators
    RobotConfigParam(const RobotConfigParam& that) = default;
    RobotConfigParam(RobotConfigParam&& that) noexcept = default;
    RobotConfigParam& operator=(const RobotConfigParam& that) = default;
    RobotConfigParam& operator=(RobotConfigParam&& that) noexcept = default;

    void resize(int new_dof_size) {
        axis_type.resize(new_dof_size, AxisType::ROTATE);
        joint_vel.resize(new_dof_size, 0);
        joint_acc.resize(new_dof_size, 0);
        joint_dec.resize(new_dof_size, 0);
        joint_jerk.resize(new_dof_size, 0);
        axis_limit_lower.resize(new_dof_size, 0);
        axis_limit_upper.resize(new_dof_size, 0);
    }
};
//////////////////机器人相关配置参数////////以上////////////
//////////////////////////////////////////////////////////////////

/*
 * MotionDynamic: 指令速度参数，关节轴/附加轴/笛卡尔/姿态
 */
struct MotionDynamic {
    double velAxis = 0;   // 关节指令速度，0~1，1为100%
    double accAxis = 0;   // 关节指令加速度，为速度的N倍，默认值为4
    double decAxis = 0;   // 关节指令减速度
    double jerkAxis = 0;  // 关节指令加加速度，为加速度的M倍，默认值为5

    // m/s m/s-2 m/s-3
    double vel = 0;   // 笛卡尔指令速度
    double acc = 0;   // 笛卡尔指令加速度，为速度的N倍，默认值为4
    double dec = 0;   // 笛卡尔指令减速度
    double jerk = 0;  // 笛卡尔指令加速度，为速度的N倍，默认值为4

    // rad/s rad/s-2 rad/s-3
    double velOri = 0;  // 笛卡尔指令角速度，默认值为（最大加速度*线速度/最大线速度）
    double accOri = 0;   // 笛卡尔指令角速度，为角速度的N倍，默认值为4
    double decOri = 0;   // 笛卡尔指令角速度
    double jerkOri = 0;  // 笛卡尔指令角速度，为角加速度的N倍，默认值为4

    // Default constructor
    MotionDynamic() = default;

    // Copy assignment operator
    MotionDynamic& operator=(const MotionDynamic& that) = default;
};

/*
 * NormDynamic: 归一化速度参数，用于doubleS规划
 */
struct NormDynamic {
    double vel = 0;   // 归一化速度
    double acc = 0;   // 归一化加速度
    double dec = 0;   // 归一化减速度
    double jerk = 0;  // 归一化加加速度

    // Default constructor
    NormDynamic() = default;

    // Default copy constructor and copy assignment operator
    NormDynamic(const NormDynamic&) = default;
    NormDynamic& operator=(const NormDynamic&) = default;

    // Default move constructor and move assignment operator
    NormDynamic(NormDynamic&&) noexcept = default;
    NormDynamic& operator=(NormDynamic&&) noexcept = default;
};
/*
 * DynNormType: 归一化参考对象
 *  NONE_TYPE：未设置类型
 *  ROBOT_AXIS：关节轴，一般出现于MOVJ指令
 *  ORIENTATION：姿态，一般出现于姿态旋转角较大的笛卡尔运动指令
 *  TRANSLATION：位移，一般出现于笛卡尔运动指令
 */
enum DynNormType { NONE_TYPE = 0, ROBOT_AXIS, ORIENTATION, TRANSLATION };

/*
 * AxisConst: 归一化参考轴/空间信息
 */
struct AxisConst {
    DynNormType normType;  //归一化参考对象
    int refIndex;          //参考轴索引号
};

/*
 * PVTPoint: 五次多项式插值点
 */
struct PVTPoint {
    double pos = 0;
    double vel = 0;
    double acc = 0;
    double time = 0;

    // Default constructor
    PVTPoint() = default;

    // Default copy constructor and copy assignment operator
    PVTPoint(const PVTPoint&) = default;
    // PVTPoint& operator=(const PVTPoint&) = default;

    // Default move constructor and move assignment operator
    PVTPoint(PVTPoint&&) noexcept = default;
    PVTPoint& operator=(const PVTPoint& that) {
        if (this != &that) {
            pos = that.pos;
            vel = that.vel;
            acc = that.acc;
            time = that.time;
        }
        return *this;
    }
};

struct WaypointsInformation {
    std::vector<std::vector<double>> waypoints;
    std::vector<std::array<double, 3>> euler_xyz;
    std::vector<std::vector<double>> time_lists;
    std::vector<double> start_vel;
    std::vector<double> start_acc;

    std::vector<double> end_vel;
    std::vector<double> end_acc;

    std::vector<double> max_vel;
    std::vector<double> max_acc;
    std::vector<double> max_jerk;

    Json::Value info;  // 附加信息

    // 默认构造函数
    WaypointsInformation() = default;

    // 带参数的构造函数
    WaypointsInformation(int size, bool fill_0 = false) {
        start_vel.resize(size);
        start_acc.resize(size);
        end_vel.resize(size);
        end_acc.resize(size);
        max_vel.resize(size);
        max_acc.resize(size);
        max_jerk.resize(size);

        if (fill_0) {
            std::fill(start_vel.begin(), start_vel.end(), 0.0);
            std::fill(start_acc.begin(), start_acc.end(), 0.0);
            std::fill(end_vel.begin(), end_vel.end(), 0.0);
            std::fill(end_acc.begin(), end_acc.end(), 0.0);
            std::fill(max_vel.begin(), max_vel.end(), 0.0);
            std::fill(max_acc.begin(), max_acc.end(), 0.0);
            std::fill(max_jerk.begin(), max_jerk.end(), 0.0);
        }
    }

    // 拷贝赋值运算符
    WaypointsInformation& operator=(const WaypointsInformation& that) {
        if (this != &that) {
            waypoints = that.waypoints;
            euler_xyz = that.euler_xyz;
            start_vel = that.start_vel;
            start_acc = that.start_acc;
            end_vel = that.end_vel;
            end_acc = that.end_acc;
            max_vel = that.max_vel;
            max_acc = that.max_acc;
            max_jerk = that.max_jerk;
            info = that.info;
        }
        return *this;
    }
};
/*
 *  MotionCommand ： 运动指令数据结构
 */
struct MotionCommand {
    MotionDynamic dyn;                                //指令速度，百分比表示
    MotionType motion_type = MotionType::NON_MOTION;  // 指令运动类型

    // MoveJ
    std::vector<double> ref_axisPos;  //参考关节值，单位为弧度
    // MoveL, MoveC
    carm::PosInformation startPos;   //起始点，单位为弧度和米
    carm::PosInformation middlePos;  //中间点，用于圆弧，单位为弧度和米
    carm::PosInformation endPos;     //末端点，单位为弧度和米
    // Topp
    WaypointsInformation topp_points;
    // moveD
    std::vector<std::vector<double>> ori_joint;
    // MOVTIME
    double plan_time;  // MOVTIME暂停时间
    // PVT
    std::vector<std::vector<PVTPoint>> pvt_points;
    std::vector<double> sp_pvt;  // start_pos_pvt 记录上一个周期的末端插补点
    // 夹爪位置
    std::vector<carm::EndEffectorData> eeff;

    Json::Value params = Json::Value::null;  //指令参数，用于存储指令的其他参数
    double trans_para;                       //平滑过渡参数，百分比表示

    MotionCommand() = default;

    // Copy constructor
    MotionCommand(const MotionCommand& that) = default;

    // Move constructor
    MotionCommand(MotionCommand&& that) noexcept = default;

    // Copy assignment operator
    MotionCommand& operator=(const MotionCommand& that) = default;

    // Move assignment operator
    MotionCommand& operator=(MotionCommand&& that) noexcept = default;

    void reset() {
        ref_axisPos.clear();
        ori_joint.clear();
        pvt_points.clear();
        eeff.clear();
        trans_para = 0.0;
        motion_type = MotionType::NON_MOTION;
        plan_time = 0.0;
        params = Json::Value::null;
    }
};

/*
 *  DoubleSStruct ： DoubleS速度规划结果
 */
struct DoubleSStruct {
    double knot_time[8];  // 7段S的时间节点
    double knot_jerk[8];  // 7段S的jerk节点
    double knot_acc[8];   // 7段S的加速度节点
    double knot_vel[8];   // 7段S的速度节点
    double knot_pos[8];   // 7段S的位移节点
    double factor = 1;    // 速度放大系数
    DoubleSStruct() {
        memset(knot_time, 0, sizeof(double) * 8);
        memset(knot_jerk, 0, sizeof(double) * 8);
        memset(knot_acc, 0, sizeof(double) * 8);
        memset(knot_vel, 0, sizeof(double) * 8);
        memset(knot_pos, 0, sizeof(double) * 8);
        factor = 1;
    }
    DoubleSStruct& operator=(const DoubleSStruct& that) {
        memcpy(this->knot_time, that.knot_time, sizeof(double) * 8);
        memcpy(this->knot_jerk, that.knot_jerk, sizeof(double) * 8);
        memcpy(this->knot_acc, that.knot_acc, sizeof(double) * 8);
        memcpy(this->knot_vel, that.knot_vel, sizeof(double) * 8);
        memcpy(this->knot_pos, that.knot_pos, sizeof(double) * 8);
        this->factor = that.factor;
        return *this;
    }
    void reset() {
        memset(knot_time, 0, sizeof(double) * 8);
        memset(knot_jerk, 0, sizeof(double) * 8);
        memset(knot_acc, 0, sizeof(double) * 8);
        memset(knot_vel, 0, sizeof(double) * 8);
        memset(knot_pos, 0, sizeof(double) * 8);
        factor = 1;
    }
};
/*
 *  JointInterpolateSrtuct ： 关节路径特征信息
 */
struct JointInterpolateSrtuct {
    std::vector<double> startPos;  //起始关节值
    std::vector<double> axisDis;   //关节移动量

    // 默认构造函数，复制构造函数，移动构造函数，复制赋值运算符，移动赋值运算符，由编译器自动生成
    JointInterpolateSrtuct() = default;
    JointInterpolateSrtuct(const JointInterpolateSrtuct&) = default;
    JointInterpolateSrtuct(JointInterpolateSrtuct&&) noexcept = default;
    JointInterpolateSrtuct& operator=(const JointInterpolateSrtuct&) = default;
    JointInterpolateSrtuct& operator=(JointInterpolateSrtuct&&) noexcept = default;
};
/*
 *  LineInterpolateSrtuct ： 直线路径特征信息
 */
struct LineInterpolateSrtuct {
    std::array<double, 3> startPos;  //起始笛卡尔位移点位
    std::array<double, 3> tangent;   //直线方向矢量

    // 默认构造函数，复制构造函数，移动构造函数，复制赋值运算符，移动赋值运算符由编译器自动生成
    LineInterpolateSrtuct() = default;
    LineInterpolateSrtuct(const LineInterpolateSrtuct&) = default;
    LineInterpolateSrtuct(LineInterpolateSrtuct&&) noexcept = default;
    LineInterpolateSrtuct& operator=(const LineInterpolateSrtuct&) = default;
    LineInterpolateSrtuct& operator=(LineInterpolateSrtuct&&) noexcept = default;
};
/*
 *  CircleInterpolateSrtuct ： 圆弧路径特征信息
 */
struct CircleInterpolateSrtuct {
    std::array<double, 3> startPos{};   // 圆弧起始点
    double radius = 0;                  // 圆弧半径
    std::array<double, 3> arcCenter{};  // 圆心坐标
    std::array<double, 3> u{};          // 圆弧曲线参数 u 圆弧起点指向圆心的向量
    std::array<double, 3> v{};          // 圆弧曲线参数 v u向量的切线方向
    std::array<double, 3> w{};          // 圆弧曲线参数 w 法向量
    bool posture_keep = false;          // 圆弧姿态保持与半径夹角一致
    double spiral_length = 0;  //圆平面上运动扩散长度，>0为渐开螺旋，<0为收敛螺旋
    double spiral_height = 0;  //用于空间圆弧作空间螺旋线运动，0表示平面圆弧（螺旋线）

    // 默认构造函数，复制构造函数，移动构造函数，复制赋值运算符和移动赋值运算符由编译器自动生成
    CircleInterpolateSrtuct() = default;
    CircleInterpolateSrtuct(const CircleInterpolateSrtuct&) = default;
    CircleInterpolateSrtuct(CircleInterpolateSrtuct&&) noexcept = default;
    CircleInterpolateSrtuct& operator=(const CircleInterpolateSrtuct&) = default;
    CircleInterpolateSrtuct& operator=(CircleInterpolateSrtuct&&) noexcept = default;
};
struct BSplineInterpolateSrtuct {
    std::vector<std::array<double, 3>> control_points;
    std::vector<std::array<double, 4>> control_quats;
    std::vector<std::array<double, 4>> ori_quats;
    std::vector<std::array<double, 4>> rot_quats;
    std::vector<double> unodes;
    std::vector<double> nodes_len;

    // 默认构造函数，复制构造函数，移动构造函数，复制赋值运算符和移动赋值运算符由编译器自动生成
    BSplineInterpolateSrtuct() = default;
    BSplineInterpolateSrtuct(const BSplineInterpolateSrtuct&) = default;
    BSplineInterpolateSrtuct(BSplineInterpolateSrtuct&&) noexcept = default;
    BSplineInterpolateSrtuct& operator=(const BSplineInterpolateSrtuct&) = default;
    BSplineInterpolateSrtuct& operator=(BSplineInterpolateSrtuct&&) noexcept = default;
};
/*
 *  BezierInterpolateSrtuct ： 贝塞尔样条路径特征信息
 */
struct BezierInterpolateSrtuct {
    std::array<double, 3> a0{};  // 5次贝塞尔系数
    std::array<double, 3> a1{};
    std::array<double, 3> a2{};
    std::array<double, 3> a3{};
    std::array<double, 3> a4{};
    std::array<double, 3> a5{};
    double ak{};  // 曲线特征参数

    bool operator==(const BezierInterpolateSrtuct& that) const {
        return std::equal(
                       a0.begin(),
                       a0.end(),
                       that.a0.begin(),
                       [](double lhs, double rhs) { return std::fabs(lhs - rhs) <= CARM_EPS; }) &&
               std::equal(
                       a1.begin(),
                       a1.end(),
                       that.a1.begin(),
                       [](double lhs, double rhs) { return std::fabs(lhs - rhs) <= CARM_EPS; }) &&
               std::equal(
                       a2.begin(),
                       a2.end(),
                       that.a2.begin(),
                       [](double lhs, double rhs) { return std::fabs(lhs - rhs) <= CARM_EPS; }) &&
               std::equal(
                       a3.begin(),
                       a3.end(),
                       that.a3.begin(),
                       [](double lhs, double rhs) { return std::fabs(lhs - rhs) <= CARM_EPS; }) &&
               std::equal(
                       a4.begin(),
                       a4.end(),
                       that.a4.begin(),
                       [](double lhs, double rhs) { return std::fabs(lhs - rhs) <= CARM_EPS; }) &&
               std::equal(a5.begin(), a5.end(), that.a5.begin(), [](double lhs, double rhs) {
                   return std::fabs(lhs - rhs) <= CARM_EPS;
               });
    }
};
/*
 *  SlerpQuatOrientation ： 直线圆弧路径首末点四元数，使用球面线性插值插补
 */
struct SlerpQuatOrientation {
    std::array<double, 4> startQuat{};   // 起始姿态四元数
    std::array<double, 4> middleQuat{};  // 中间点姿态四元数
    std::array<double, 4> endQuat{};     // 末端点姿态四元数

    // 默认构造函数，复制构造函数，移动构造函数，复制赋值运算符和移动赋值运算符由编译器自动生成
    SlerpQuatOrientation() = default;
    SlerpQuatOrientation(const SlerpQuatOrientation&) = default;
    SlerpQuatOrientation(SlerpQuatOrientation&&) noexcept = default;
    SlerpQuatOrientation& operator=(const SlerpQuatOrientation&) = default;
    SlerpQuatOrientation& operator=(SlerpQuatOrientation&&) noexcept = default;
};
/*
 *  EulerOrientation ： 贝塞尔路径首末点欧拉角，使用五次样条曲线插补
 */
struct EulerOrientation {
    std::array<double, 3> startEuler{};                  // 起始姿态欧拉角
    std::array<double, 3> endEuler{};                    // 末端点姿态欧拉角
    std::array<std::array<double, 6>, 3> quinticCoef{};  // 欧拉角五次样条曲线系数

    // 默认构造函数，复制构造函数，移动构造函数，复制赋值运算符和移动赋值运算符由编译器自动生成
    EulerOrientation() = default;
    EulerOrientation(const EulerOrientation&) = default;
    EulerOrientation(EulerOrientation&&) noexcept = default;
    EulerOrientation& operator=(const EulerOrientation&) = default;
    EulerOrientation& operator=(EulerOrientation&&) noexcept = default;
};
/*
 *  BaseTrajectory ： 基础路径信息共同体
 */
struct BaseTrajectory {
    JointInterpolateSrtuct joint;    // 关节路径
    LineInterpolateSrtuct line;      // 直线路径
    CircleInterpolateSrtuct circle;  // 圆弧路径
    BezierInterpolateSrtuct bezier;  // 贝塞尔路径

    // 默认构造函数、复制构造函数、移动构造函数、复制赋值运算符和移动赋值运算符由编译器自动生成
    BaseTrajectory() = default;
    BaseTrajectory(const BaseTrajectory&) = default;
    BaseTrajectory(BaseTrajectory&&) noexcept = default;
    BaseTrajectory& operator=(const BaseTrajectory&) = default;
    BaseTrajectory& operator=(BaseTrajectory&&) noexcept = default;
};
/*
 *  BaseOrientation ： 路径姿态信息
 */
struct BaseOrientation {
    SlerpQuatOrientation slerp;  // 直线圆弧使用
    EulerOrientation quintic;    // 贝塞尔路径使用

    // 默认构造函数、复制构造函数、移动构造函数、复制赋值运算符和移动赋值运算符由编译器自动生成
    BaseOrientation() = default;
    BaseOrientation(const BaseOrientation&) = default;
    BaseOrientation(BaseOrientation&&) noexcept = default;
    BaseOrientation& operator=(const BaseOrientation&) = default;
    BaseOrientation& operator=(BaseOrientation&&) noexcept = default;
};

/*
 *  TrajectoryInterpolateSrtuct ： 轨迹插补数据结构
 */
struct TrajectoryInterpolateSrtuct {
    MotionType motion_type = NON_MOTION;  // 指令类型 MVJ/L/C
    PathType path_type = PATH_NONE;       // 路径类型 JOINT/LINE/ARC/BEZIER
    int executionNbr = -1;  // 指令执行号，平滑路径与当前路径执行行号一致
    int toolNbr = -1;       // 工具号
    int userNbr = -1;       // 用户号

    MotionDynamic cmdDyn;  // Copy from motion command,用于重启规划
    NormDynamic normDyn;   // Normalization from cmdDyn,用于常规流程规划

    double vs = 0, ve = 0;    // 首末速度
    double startNormPos = 0;  // 归一化起始位置（0-1）
    double endNormPos = 0;    // 归一化终止位置（0-1）

    double trans_para = 0;  // 平滑参数
    double length = 0;      // 路径笛卡尔空间长度
    double oriLen = 0;      // 路径姿态空间旋转角度
    double normLen = 0;     // 归一化长度（0-1）

    AxisConst normalRefInfo;      // 归一化参考轴/空间
    DoubleSStruct doubleS_data0;  // 归一化空间速度规划
    DoubleSStruct doubleS_data1;  // 四次四元数样条拟合速度规划结果，姿态
    std::vector<double> ref_axisPos;  // 参考关节值//逆解使用，表示为每段轨迹起点的关节值

    BaseTrajectory basePath;  // 基础路径特征信息
    BaseOrientation baseOri;  // 路径姿态信息

    BSplineInterpolateSrtuct bspline;

    Json::Value info;

    std::vector<double> start_pos;
    std::vector<double> end_pos;

    double start_duration = 0;  //起始插补时间，非0时用于平滑路径速度衔接

    // 默认构造函数、复制构造函数、移动构造函数、复制赋值运算符、移动赋值运算符由编译器自动生成
    TrajectoryInterpolateSrtuct() = default;
    TrajectoryInterpolateSrtuct(const TrajectoryInterpolateSrtuct&) = default;
    TrajectoryInterpolateSrtuct(TrajectoryInterpolateSrtuct&&) noexcept = default;

    TrajectoryInterpolateSrtuct& operator=(const TrajectoryInterpolateSrtuct&) = default;
    TrajectoryInterpolateSrtuct& operator=(TrajectoryInterpolateSrtuct&&) noexcept = default;
};
