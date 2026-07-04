#pragma once

#include <iostream>
#include <stdio.h>
#include <string>
#include <map>
// using namespace std;
#include "cross_platform_def.h"
//#ifndef _WIN32
//    #include <dirent.h>
//    #include <unistd.h>
//    #include <sys/prctl.h>
//    #include <sys/stat.h>
//    #define stat_func(path, buf) lstat(path, buf)
//    #define stat_struct struct stat
//    #define log_sleep(t) (usleep(t))
//#else
//    #include <direct.h>
//    #ifndef _WIN32_WINNT
//        #define _WIN32_WINNT _WIN32_WINNT_WIN8
//    #endif
//
//    #define stat_func(path, buf) _stat(path, buf)
//    #define stat_struct struct _stat64i32
//
//    #define HAVE_STRUCT_TIMESPEC
//    #define _TIMESPEC_DEFINED
//    #define PR_GET_NAME 0
//    static void prctl(int op, char* text){
//        text[0] = 'w';
//        text[1] = 'i';
//        text[2] = 'n';
//        text[3] = '\0';
//    }
//    #define log_sleep(t) (_sleep(t))
//#endif

extern std::string set_working_dir(std::string dir_type, std::string package_name);
extern std::map<std::string, int> get_proc_status(int pid);
extern int getVmRSS();

namespace carm{
#define SYSTEM_ERROR_CODE_GROUP 1
#define CARM_EXTRA_ARM_ERROR_CODE_GROUP 200
#define MC_CONTROLLLER_ERROR_CODE_GROUP 1001
#define MC_CONTROLLLER_TASK_FLOW_GROUP 1501
#define MOTOR_CONTROL_GROUP 2001
#define MC_CONTROLLER_SDK_GROUP 2501
#define CMOTION_ERROR_CODE_GROUP 3201
#define TASK_FLOW_ERROR_CODE_GROUP 3501

#define WARNING_CODE_GROUP 3001
enum CarmErrorCode {
    ERR_NONE = 0,
    ERR_ENCRYPTION = SYSTEM_ERROR_CODE_GROUP,  // 控制器加密狗鉴权失败

    ERR_PROGRAM_CODE,                       //程序错误，程序员解决
    ERR_SYSTEM_CONFIG,                      //配置错误，程序员/部署人员解决
    ERR_SYSTEM_EXECUTION,                   //系统启动错误，程序员解决
    ERR_COMMUNICATION,                      //通讯错误，检查网络ip, 端口port

    ERR_EMERGENCY_STOP,                     //急停
    ERR_MODE_REQUEST,                       //不支持的模式，可能由于功能未支持
    ERR_MOTION_SPEED_EXCEED,                //控制器运动超速，一般需要程序员解决
    ERR_JOINT_LIMIT_EXCEED,                 //关节运动超限位，检查指令目标位置
    ERR_CMD_UNMATCH,                        //指令完成id与下发id不匹配

    ERR_CARM_REMOTE_REQUEST,                //通讯协议错误，请检查下发指令
    ERR_CARM_TASK_BROADCAST,                //控制器任务广播错误，发生在任务执行之前，检查json指令是否正确，机械臂停止运动，复位
    ERR_TASK_EXECUTION,                     //控制器任务执行错误，机械臂停止运动，复位

    ERR_COMPENSATOR_EXECUTION,              //补偿器（力控）出错，程序员解决
    ERR_INTERPOLATOR_PLAN,                  //插补器规划错误，检查路径是否合理，速度参数等
    ERR_INTERPOLATOR_EXECUTION,             //插补器执行错误，程序员解决
    ERR_KINEMATICS_ERROR,                   //运动学错误，检查是否奇异
    ERR_DYNAMICS_ERROR,                     //动力学错误，程序员解决
    ERR_INTERPOLATION,                      //插补器插补失败.

    ERR_FORCE_SENSOR_OPERATION,             //力传感器通讯问题
    ERR_FORCE_SENSOR_THRESHOLD_EXCEED,      //力传感器阈值超限

    ERR_CMD_PROTOCOL,                       //指令协议错误
    ERR_FUNCTION_UNSUPPORT,                 //功能未支持

    ERR_TOOL_OPERATION,                     //工具操作错误

    ERR_EXTRA_ARM_COMMUNICATION = CARM_EXTRA_ARM_ERROR_CODE_GROUP,            //外接臂通讯问题，检查网络ip, 端口port
    ERR_EXTRA_ARM_OPERATION,                //外接臂远程操作请求错误
    ERR_EXTRA_ARM_STATE,                    //外接臂状态错误，复位
    ERR_EXTRA_ARM_SERVO_OFF,            //外接臂伺服关闭
    ERR_EXTRA_ARM_FSM_ERROR,              //外接臂状态错误
    ERR_EXTRA_ARM_DATA_INVALID,            //外接臂数据无效 
    ERR_EXTRA_ARM_COLLISION,                //外接臂碰撞
    ERR_EXTRA_ARM_ERROR_END,

    ERR_PROCESS_EXECUTION,                              //工艺执行错误

    ERR_MOTOR_STATE = MC_CONTROLLLER_ERROR_CODE_GROUP,  //通用控制器电机错误
    ERR_MOTOR_COMMUNICATION,                            //连接伺服sdk失败
    ERR_MOTOR_MODE,                                     //电机模式错误
    ERR_MOTOR_DISABLE,                                  //电机未使能
    ERR_MOTOR_SYNC,                                     //电机轴跟随错误
    ERR_JSON_TASK_PLAN,
    ERR_JSON_TASK_EXECUTE,                              //json任务执行错误
    ERR_TRAJ_OPT,                                      //通用控制器轨迹优化错误

    ERR_MC_ARC_PLAN,                                    //通用控制器圆弧规划错误
    ERR_MOVT_PLAN,                                      //通用控制器topp规划错误
    ERR_PVT_PLAN,                                       //通用控制器pvt规划错误
    ERR_MOVD_PLAN,                                      //通用控制器路径运动规划错误

    ERR_KINEMATICS_CONFIG,                              //通用控制器运动学配置错误
    ERR_VELOCITY_PLAN,                                  //通用控制器速度规划错误
    ERR_LOOKAHEAD,                                      //通用控制器前瞻规划错误
    ERR_PARAMTER_TYPE,                                  //通用控制器参数类型错误
    ERR_MC_ECAM,                                        //通用控制器电子凸轮错误
    ERR_GAER_FOLLOW_ERROR,                              //通用控制器龙门跟随误差过大

    ERR_BLOCKLY_PARSE = MC_CONTROLLLER_TASK_FLOW_GROUP, //通用控制器blockly解析错误
    ERR_JSON_PARSE,                                     //通用控制器json解析错误  
    ERR_CMD_CALCULATE,                                  //通用控制器指令计算错误  
    ERR_TRAJ_SMOOTH_FAILED,                             //通用控制器轨迹平滑失败

    ERR_MOTOR_SERVER_INIT = MOTOR_CONTROL_GROUP,        // 电机控制服务初始化失败
    ERR_MOTOR_CONTROLLER_INIT,                          // 电机控制器初始化失败
    ERR_IO_MODULE_INIT,                                 // IO MODULE初始化失败
    ERR_RTU_INIT,                                       // RTU初始化失败
    ERR_ETHERCAT_INIT,                                  // ETHERCAT初始化失败
    ERR_AXIS_ID_OUT_OF_RANGE,                           // 轴ID超出范围
    ERR_SERVO_ID_OUT_OF_RANGE,                          // 伺服ID超出范围
    ERR_MOTOR_ID_OUT_OF_RANGE,                          // 电机ID超出范围
    ERR_ETHERCAT_ACTIVATE,                              // ETHERCAT主站激活失败
    ERR_ETHERCAT_ONLINE,                                // ETHERCAT从站在线情况异常
    ERR_NOT_SUPPORT_OP,                                 // 伺服不支持对应的OP模式
    ERR_CHANGE_OP_FAIL,                                 // 伺服OP切换失败
    ERR_CAN_INIT,                                       // CAN初始化失败
    ERR_PARSE_PARAM,                                    // 解析配置文件失败

    ERR_ARGUMENT_OUT_OF_RANGE = MC_CONTROLLER_SDK_GROUP,    // 参数超出范围
    ERR_ARGUMENT_INVALID,                                   // 参数无效
    ERR_INVALID_ARRAY_SIZE,                                 // 数组大小错误
    ERR_RESPONSE_TIMEOUT,                                   // 响应超时
    ERR_RESPONSE_FORMAT,                                    // 响应格式错误
    ERR_RESPONSE_ERROR,                                     // 响应返回错误
    ERR_SHMEM_NO_COPY,                                      //? 共享内存数据未复制到本地，操作错误

    //警告
    WARN_MESSAGE = WARNING_CODE_GROUP,//3001

    ///////////////////////////////////////////
    // MOTION - cmotion
    // 避障规划相关错误码，任务流程检测到该类错误不中断
    ERR_AUTO_PLAN_FAILED = CMOTION_ERROR_CODE_GROUP,
    ERR_COMPUTE_JACOBIAN,
    ERR_PLAN_SCENCE_ERROR,
    ERR_CHOMP_ERROR,
    ERR_OMPL_ERROR,
    ERR_COLLISION_DETECT,
    ERR_DISTANCE_FIELD,
    ERR_ROBOT_MODEL_CONFIG_ERROR,
    ERR_ROBOT_MODEL,
    ERR_ROBOT_STATE,
    ERR_TRANSFORMS,
    ERR_MOTION_PLANNING_CONTEXT,
    ERR_KINEMATIC_CONSTRAINTS,
    /////////////////////////////////////////////////
    //Task Flow
    ERR_TASK_JSON_FILE = TASK_FLOW_ERROR_CODE_GROUP,    //json任务文件错误，检查json文件
    ERR_DATA_JSON_FILE,                                 //json数据文件错误，检查数据文件
    ERR_DATA_MATCH,                                     //任务计算数据索引错误，检查json任务文件及数据文件是否存在
    ERR_TASK_PLAN,                                      //任务计算错误，执行时将跳过该类错误的执行
    ERR_REMOTE_REQUEST,                                 //远程请求错误，检查通讯协议
    ERR_TASK_BROADCAST,                                 //任务广播，需复位
    ERR_MATCH_ONLINE,                                   //匹配失败
    ERR_CM_UPDATE_ENV,                                  //cmotion更新环境信息失败，工具，base pose
    ERR_MOTION_PLAN,                                    //规划相关
    //////////////////////////////////////////////////

    //工艺包错误
    ProcessError = 4000,
} ;
/**
 * @brief log manager日志等级
 * 
 */
enum LogLevel { LOG_DEBUG = -1, LOG_INFO = 0, LOG_WARNING, LOG_ERROR };
struct LogMessage {
    LogLevel lv = LOG_INFO;
    CarmErrorCode err_code = (CarmErrorCode)0;
    std::string log_msg = "";

    LogMessage() {}
    LogMessage(const LogMessage& that) {
        lv = that.lv;
        err_code = that.err_code;
        log_msg = that.log_msg;
    }
    void operator=(const LogMessage& that) {
        lv = that.lv;
        err_code = that.err_code;
        log_msg = that.log_msg;
    }
};

 static std::map<std::string, std::string> color_str_map{
     {"none", "\033[0m"},
     {"bold", "\033[1m"},
     {"\033[0m", "none"},
     {"\033[30m", "black"},
     {"\033[31m", "red"},
     {"\033[32m", "green"},
     {"\033[33m", "yellow"},
     {"\033[34m", "blue"},
     {"\033[35m", "purple"},
     {"\033[36m", "cyan"},
     {"\033[37m", "white"},
     {"\033[40m", "black_background"},
     {"\033[41m", "red_background"},
     {"\033[42m", "green_background"},
     {"\033[43m", "yellow_background"},
     {"\033[44m", "blue_background"},
     {"\033[45m", "purple_background"},
     {"\033[46m", "cyan_background"},
     {"\033[47m", "white_background"},
 };
enum class LogColor{
    none,
    bold,
    black,
    red,
    green,
    yellow,
    blue,
    purple,
    cyan,
    white,
    black_background,
    red_background,
    green_background,
    yellow_backgroundg,
    blue_background,
    purple_background,
    cyan_background,
    white_background,
    fg_136,
    bit_color = 100,
};
extern std::string getBitColor(int bit);
 static std::map<LogColor, std::string> enum_color_map{
     {LogColor::none, "\033[0m"},
     {LogColor::bold, "\033[1m"},
     {LogColor::black, "\033[30m"},
     {LogColor::red, "\033[31m"},
     {LogColor::green, "\033[32m"},
     {LogColor::yellow, "\033[33m"},
     {LogColor::blue, "\033[34m"},
     {LogColor::purple, "\033[35m"},
     {LogColor::cyan, "\033[36m"},
     {LogColor::white, "\033[37m"},
     {LogColor::black_background, "\033[40m"},
     {LogColor::red_background, "\033[41m"},
     {LogColor::green_background, "\033[42m"},
     {LogColor::yellow_backgroundg, "\033[43m"},
     {LogColor::blue_background, "\033[44m"},
     {LogColor::purple_background, "\033[45m"},
     {LogColor::cyan_background, "\033[46m"},
     {LogColor::white_background, "\033[47m"},

     {LogColor::fg_136, "\033[38;5;136m"},
 };
}
 static std::map<carm::CarmErrorCode, std::string> carm_err_code_map{
     {carm::CarmErrorCode::ERR_NONE, "ERR_NONE"},
     {carm::CarmErrorCode::ERR_ENCRYPTION, "ERR_ENCRYPTION"},

     {carm::CarmErrorCode::ERR_PROGRAM_CODE, "ERR_PROGRAM_CODE"},                                        //程序错误，程序员解决
     {carm::CarmErrorCode::ERR_SYSTEM_CONFIG, "ERR_SYSTEM_CONFIG"},                                      //配置错误，程序员/部署人员解决
     {carm::CarmErrorCode::ERR_SYSTEM_EXECUTION, "ERR_SYSTEM_EXECUTION"},                                //系统启动错误，程序员解决
     {carm::CarmErrorCode::ERR_COMMUNICATION, "ERR_COMMUNICATION"},                                      //通讯错误，检查网络ip, 端口port
     {carm::CarmErrorCode::ERR_EXTRA_ARM_COMMUNICATION, "ERR_EXTRA_ARM_COMMUNICATION"},                  //外接臂通讯问题，检查网络ip, 端口port
     {carm::CarmErrorCode::ERR_FORCE_SENSOR_OPERATION, "ERR_FORCE_SENSOR_OPERATION"},                    //力传感器通讯问题

     {carm::CarmErrorCode::ERR_EMERGENCY_STOP, "ERR_EMERGENCY_STOP"},                                    //急停
     {carm::CarmErrorCode::ERR_MODE_REQUEST, "ERR_MODE_REQUEST"},                                        //不支持的模式，可能由于功能未支持
     {carm::CarmErrorCode::ERR_MOTION_SPEED_EXCEED, "ERR_MOTION_SPEED_EXCEED"},                          //控制器运动超速，一般需要程序员解决
     {carm::CarmErrorCode::ERR_JOINT_LIMIT_EXCEED, "ERR_JOINT_LIMIT_EXCEED"},                            //关节运动超限位，检查指令目标位置
     {carm::CarmErrorCode::ERR_CMD_UNMATCH, "ERR_CMD_UNMATCH"},                                          //指令完成id与下发id不匹配

     {carm::CarmErrorCode::ERR_CARM_REMOTE_REQUEST, "ERR_CARM_REMOTE_REQUEST"},                          //通讯协议错误，请检查下发指令
     {carm::CarmErrorCode::ERR_CARM_TASK_BROADCAST, "ERR_CARM_TASK_BROADCAST"},                          //控制器任务广播错误，发生在任务执行之前，检查json指令是否正确，机械臂停止运动，复位

     {carm::CarmErrorCode::ERR_COMPENSATOR_EXECUTION, "ERR_COMPENSATOR_EXECUTION"},                      //补偿器（力控）出错，程序员解决
     {carm::CarmErrorCode::ERR_INTERPOLATOR_PLAN, "ERR_INTERPOLATOR_PLAN"},                              //插补器规划错误，检查路径是否合理，速度参数等
     {carm::CarmErrorCode::ERR_INTERPOLATOR_EXECUTION, "ERR_INTERPOLATOR_EXECUTION"},                    //插补器执行错误，程序员解决
     {carm::CarmErrorCode::ERR_KINEMATICS_ERROR, "ERR_KINEMATICS_ERROR"},                                //运动学错误，检查是否奇异
     {carm::CarmErrorCode::ERR_DYNAMICS_ERROR, "ERR_DYNAMICS_ERROR"},                                    //动力学错误，程序员解决

     {carm::CarmErrorCode::ERR_EXTRA_ARM_OPERATION, "ERR_EXTRA_ARM_OPERATION"},                          //外接臂远程操作请求错误
     {carm::CarmErrorCode::ERR_EXTRA_ARM_STATE, "ERR_EXTRA_ARM_STATE"},                                  //外接臂状态错误，复位
     {carm::CarmErrorCode::ERR_EXTRA_ARM_COLLISION, "ERR_EXTRA_ARM_COLLISION"},                          //外接臂碰撞
     {carm::CarmErrorCode::ERR_FORCE_SENSOR_THRESHOLD_EXCEED, "ERR_FORCE_SENSOR_THRESHOLD_EXCEED"},      //力传感器阈值超限

     {carm::CarmErrorCode::ERR_AUTO_PLAN_FAILED, "ERR_AUTO_PLAN_FAILED"},
     {carm::CarmErrorCode::ERR_COMPUTE_JACOBIAN, "ERR_COMPUTE_JACOBIAN"},
     {carm::CarmErrorCode::ERR_PLAN_SCENCE_ERROR, "ERR_PLAN_SCENCE_ERROR"},
     {carm::CarmErrorCode::ERR_CHOMP_ERROR, "ERR_CHOMP_ERROR"},
     {carm::CarmErrorCode::ERR_OMPL_ERROR, "ERR_OMPL_ERROR"},
     {carm::CarmErrorCode::ERR_COLLISION_DETECT, "ERR_COLLISION_DETECT"},
     {carm::CarmErrorCode::ERR_DISTANCE_FIELD, "ERR_DISTANCE_FIELD"},
     {carm::CarmErrorCode::ERR_ROBOT_MODEL_CONFIG_ERROR, "ERR_ROBOT_MODEL_CONFIG_ERROR"},
     {carm::CarmErrorCode::ERR_ROBOT_MODEL, "ERR_ROBOT_MODEL"},
     {carm::CarmErrorCode::ERR_ROBOT_STATE, "ERR_ROBOT_STATE"},
     {carm::CarmErrorCode::ERR_TRANSFORMS, "ERR_TRANSFORMS"},
     {carm::CarmErrorCode::ERR_MOTION_PLANNING_CONTEXT, "ERR_MOTION_PLANNING_CONTEXT"},
     {carm::CarmErrorCode::ERR_KINEMATIC_CONSTRAINTS, "ERR_KINEMATIC_CONSTRAINTS"},

     {carm::CarmErrorCode::ERR_TASK_JSON_FILE, "ERR_TASK_JSON_FILE"},                                //json任务文件错误，检查json文件
     {carm::CarmErrorCode::ERR_DATA_JSON_FILE, "ERR_DATA_JSON_FILE"},                                //json数据文件错误，检查数据文件
     {carm::CarmErrorCode::ERR_DATA_MATCH, "ERR_DATA_MATCH"},                                        //任务计算数据索引错误，检查json任务文件及数据文件是否存在
     {carm::CarmErrorCode::ERR_TASK_PLAN, "ERR_TASK_PLAN"},                                          //任务计算错误，执行时将跳过该类错误的执行
     {carm::CarmErrorCode::ERR_REMOTE_REQUEST, "ERR_REMOTE_REQUEST"},                                //远程请求错误，检查通讯协议
     {carm::CarmErrorCode::ERR_TASK_BROADCAST, "ERR_TASK_BROADCAST"},                                //任务广播，需复位
     {carm::CarmErrorCode::ERR_TASK_EXECUTION, "ERR_TASK_EXECUTION"},                                //任务执行，需复位
     {carm::CarmErrorCode::ERR_MATCH_ONLINE, "ERR_MATCH_ONLINE"},                                    //匹配失败
     {carm::CarmErrorCode::ERR_CM_UPDATE_ENV, "ERR_CM_UPDATE_ENV"},                                  //cmotion更新环境信息失败，工具，base pose

     {carm::CarmErrorCode::WARN_MESSAGE, "WARN_MESSAGE"},//3001
 };

#define RET_CODE(code) static_cast<int>(carm::CarmErrorCode::code)
#define RET_OK static_cast<int>(carm::CarmErrorCode::ERR_NONE)
