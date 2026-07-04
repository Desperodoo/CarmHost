#pragma once

#include <map>

#include "types/carm_state_define.h"

namespace carm_fsm {
enum class FsmMode {
    ERROR = -1,    // 错误，异常
    IDLE,          // 空闲状态
    POSITION,      // 点位控制模式
    MIT,           // MIT控制模式
    CURRENT,       // 电流控制
    PF,            // 力位混合模式
    TELEOPERATION  // 遥操作模式
};
enum ServoMode {
    ERROR = -1,  // 错误异常
    IDLE,        // 空闲状态
    POSITION,    // 位置模式
    MIT,         // MIT模式
    CURRENT,     // 电流模式
    PF           // 力位混合模式
};
static std::map<FsmMode, std::string> fsm_mode_str_map{{FsmMode::ERROR, "ERROR"},
                                                       {FsmMode::IDLE, "IDLE"},
                                                       {FsmMode::POSITION, "POSITION"},
                                                       {FsmMode::CURRENT, "CURRENT"},
                                                       {FsmMode::MIT, "MIT"},
                                                       {FsmMode::TELEOPERATION, "TELEOPERATION"},
                                                       {FsmMode::PF, "PF"}};
//存在一个状态机对应多种模式，但一个状态机仅允许有一种控制模式，即点位控制或力矩控制
static std::map<carm_fsm::FsmMode, carm_fsm::ServoMode> use_fsm_map{
        {FsmMode::ERROR, ServoMode::ERROR},
        {FsmMode::IDLE, ServoMode::IDLE},
        {FsmMode::POSITION, ServoMode::POSITION},
        {FsmMode::CURRENT, ServoMode::CURRENT},
        {FsmMode::MIT, ServoMode::MIT},
        {FsmMode::TELEOPERATION, ServoMode::CURRENT},
        {FsmMode::PF, ServoMode::PF}};
}  // namespace carm_fsm