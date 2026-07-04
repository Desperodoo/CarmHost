#pragma once

#include "carm_interpolator_abstract.h"
#include "carm_utilities/data_queue.hpp"
#include "param_config.h"
struct MoveDirectlyInterpolateData {
    bool isSet = false;  //是否已经设置

    std::vector<std::vector<double>> waypoints;
    std::vector<double> gripperpoints;
    bool gripper_linkage = false;

    unsigned total_output_cnts = 0;  //总的插补数
    unsigned cur_output_cnt = 0;     //当前插补数

    void setPlanned(double step, double total_cnts) {
        cur_output_cnt = 1;
        total_output_cnts = total_cnts;
        isSet = true;
    }

    /**
     * @brief  getInterpolateCnt 计算当前插补周期计数
     *
     * @param curCnt 当前插补计数
     * @return true 当前路径进行插补
     * @return false 已到达路径末端，进行下一路径插补
     */
    bool getInterpolateCnt(int& curCnt) {
        if (cur_output_cnt < total_output_cnts) {
            curCnt = cur_output_cnt;
            cur_output_cnt++;
        } else {
            reset();
            return false;
        }
        if (curCnt < 0) {
            // to deal error here,
            return false;
        }
        return true;
    }
    /**
     * @brief  reset 插补结构体复位
     *
     */
    void reset() {
        isSet = false;
        waypoints.clear();
        total_output_cnts = 0;
        cur_output_cnt = 0;
        gripper_linkage = false;
    }
};
struct MoveDirectlyCacheInterpolateData {
    std::string id = "";
    std::vector<std::vector<double>> waypoints;
};

class MoveDirectlyInterpolator : public InterpolatorAbstract {
public:
    MoveDirectlyInterpolator();
    ~MoveDirectlyInterpolator();
    virtual InterpolatorState init(MotionCommand& cmd) override;

    virtual InterpolatorState runOnline(carm::PosInformation& interpolatePos) override;
    virtual void reset() override;

    void setCacheData(const MoveDirectlyCacheInterpolateData& data) { cache_data_.push_back(data); }

private:
    carm::RobotState cur_joint_state_;

    int waypoint_index_ = 0;
    double adjust_step_ = 0.0;

    MoveDirectlyInterpolateData move_data_;
    DataQueue<MoveDirectlyCacheInterpolateData> cache_data_;
};