#pragma once

#include "log_manager.h"
#include "carm_utilities/data_queue.hpp"

#define MIN_FACTOR_LEVEL 0
#define MAX_FACTOR_LEVEL 10
#define MIN_RESPONSE_LEVEL 1
#define MAX_RESPONSE_LEVEL 10000

namespace carm
{
    class RegulatorAbstract
    {
    public:
        std::string id_name_;
        double current_factor_ = 1.0;     // 当前参数
        double target_factor_ = 1.0;       // 目标参数
        double increment_step_;      // 每一步的增量
        bool is_finsh_ = true;              // 完成标志
    public:
        RegulatorAbstract(const std::string& id) { 
            id_name_ = id;
        }
        ~RegulatorAbstract() {}

        double getFactor() const {
            return current_factor_;
        }
        // 设置几个循环后达到目标点，可以随时被更新，只是跟踪作用
        void setTarget(double target_factor, int step_to_target) {      
            minfo("%C%S set factor %f, response cnt %d", 245, id_name_, target_factor, step_to_target);
            int step = std::max(step_to_target, 1);
            target_factor_ = target_factor;
            increment_step_ = (target_factor_ - current_factor_) / step;
            is_finsh_ = false;
        }
        // 用于更新减速机制，因为有设置缓停
        bool update() {
            if (!is_finsh_){
                if (std::abs(current_factor_ - target_factor_) 
                    > std::abs(increment_step_)) {
                    current_factor_ += increment_step_;
                } else {
                    current_factor_ = target_factor_;
                    is_finsh_ = true;
                }
                return true;
            }
            return false;
        }
    };
}