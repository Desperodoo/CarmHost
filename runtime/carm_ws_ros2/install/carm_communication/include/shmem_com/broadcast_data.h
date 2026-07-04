#pragma once
#include "contribute.h"
#define SHMEM_MAX_SLAVE_NUM 64    // 最大从站数量
#define SHMEM_MAX_ARM_NUM 4       // 最大逻辑机器数量
#define SHMEM_MAX_STRING_SIZE 256 // 最大字符串大小

namespace carm
{
#pragma pack(push, 4) // 设置结构体对齐方式为4字节对齐
    struct ShmemBroadcastData
    {
        struct RTUData
        {
            struct RTUDataBoard
            {
                uint64_t data[SHMEM_MAX_SLAVE_NUM];
                int size = 0; // rtu io size
            };
            RTUDataBoard ad_list[SHMEM_MAX_SLAVE_NUM];
            RTUDataBoard da_list[SHMEM_MAX_SLAVE_NUM];
            RTUDataBoard ctrl_list[SHMEM_MAX_SLAVE_NUM];
            RTUDataBoard status_list[SHMEM_MAX_SLAVE_NUM];
            RTUDataBoard di_list[SHMEM_MAX_SLAVE_NUM];
            RTUDataBoard do_list[SHMEM_MAX_SLAVE_NUM];
            int size = 0; // rtu board size
        };
        struct ArmData
        {
            struct AxisData
            {
                int axis_mode = 0;
                int axis_run_state = 0;
                int axis_servo = 0;
                int axis_err_code = 0;
                char axis_err_msg[SHMEM_MAX_STRING_SIZE];
            };
            int tool = 0;                    // 工具坐标系
            int user = 0;                    // 用户坐标系
            int axis_size = 0;               // 轴数量
            double pos[SHMEM_MAX_SLAVE_NUM]; // joints pos or joints vel
            double vel[SHMEM_MAX_SLAVE_NUM];
            double plan_pos[SHMEM_MAX_SLAVE_NUM];
            double plan_vel[SHMEM_MAX_SLAVE_NUM];
            AxisData axises[SHMEM_MAX_SLAVE_NUM];
        };

        int arm_size = 0;                     // 逻辑机器数量
        int arm_idx = 0;                      // 当前逻辑机器索引
        int count = 0;                        // 发送次数
        bool debug = false;                   // 调试模式
        bool servo = false;                   // 使能状态
        char arm_name[SHMEM_MAX_STRING_SIZE]; // 逻辑机器名称
        int err_code;                         // 错误码
        char err_msg[SHMEM_MAX_STRING_SIZE];  // 错误信息
        int fsm_state;                        // 状态机状态
        int state = -1;                       // 状态
        int v_per = 0;                        // 速度百分比
        int emg_state = 0;                    // 急停按钮状态
        int encryption_state = 0;             // 加密狗加密状态变化
        int rtu_size = 0;                     // rtu 模块数量
        int group_id = -1;                    // 任务并行执行返回的组id
        char task_key[SHMEM_MAX_STRING_SIZE]; // 任务唯一标识

        RTUData rtu[SHMEM_MAX_SLAVE_NUM];
        ArmData arm[SHMEM_MAX_ARM_NUM];

        //! motor control state
        // TODO getEcatSlaveSdo
        // TODO getServoDOValue
        // TODO getServoDIValue
    };
    static_assert(sizeof(ShmemBroadcastData) <= SHMEM_BROADCAST_AREA_SIZE, "broadcast area size less than expect");
#pragma pack(pop) // 恢复默认对齐方式
}
