#pragma once

#include "carm_interpolator_abstract.h"
#include "param_config.h"
struct BasicInterpolateData {
    bool isSet = false;  //是否已经设置

    TrajectoryInterpolateSrtuct path;  //运动路径

    unsigned totalOutputCnt = 0;  //总的插补数
    unsigned outputCnt = 0;       //当前插补数
    /**
     * @brief  setPlanned 接收plan的路径信息并初始化插补结构体
     *
     * @param traj plan的路径信息
     */
    void setPlanned(const TrajectoryInterpolateSrtuct& traj, double step) {
        // minfo("set interpolate trajecotry, type %d", traj.motion_type);
        outputCnt = 1;
        totalOutputCnt = (int) (traj.doubleS_data0.knot_time[7] / step + 0.5);
        // minfo("total counts %d, duration %f", totalOutputCnt, traj.doubleS_data0.knot_time[7]);
        // print_array("start pos", traj.start_pos, traj.start_pos.size());
        // print_array("end pos", traj.end_pos, traj.end_pos.size());
        // memcpy(&path, &traj, sizeof(TrajectoryInterpolateSrtuct));
        isSet = true;
    }
    /**
     * @brief  getInterpolateCnt 计算当前插补周期计数
     *
     * @param curCnt 当前插补计数
     * @param bOverlap 是否进入叠加平滑
     * @return true 当前路径进行插补
     * @return false 已到达路径末端，进行下一路径插补
     */
    bool getInterpolateCnt(int& curCnt) {
        if (outputCnt <= totalOutputCnt) {
            curCnt = outputCnt;
            outputCnt++;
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
        totalOutputCnt = 0;
        outputCnt = 0;
    }
};

class InterpolatorAdaptor;
class BasicInterpolator : public InterpolatorAbstract {
public:
    BasicInterpolator() { setInterpolatorType(InterpolatorType::Basic); }
    ~BasicInterpolator() {}
    virtual InterpolatorState init(MotionCommand& cmd) override;

    virtual InterpolatorState runOnline(carm::PosInformation& interpolatePos) override;
    virtual bool stopRunning() override;
    virtual void setExtraProperty(const Json::Value& params) override;
    virtual void reset() override;

public:
    // InterpolatorState init(TrajectoryInterpolateSrtuct& traj);
    Json::Value getPlanResult() { return plan_result_; }
    BasicInterpolateData& getInterpolateData() { return basic_path_; }
    bool getPoint(const carm::PosInformation& input, carm::PosInformation& output);

private:
    void printCommand(const MotionCommand& cmd);
    void unitConversion(MotionCommand& cmd, const RobotConfigParam& robotParam);
    void inverseKinematic(carm::PosInformation& interpolatePos);

private:
    bool is_same_point_ = false;

    BasicInterpolateData basic_path_;
    MotionTypeText motion_type_name;

    double path_pos_ = 0;  //插补位置（归一化）
    double path_vel_ = 0;  //插补速度（归一化）
    double path_acc_ = 0;  //插补加速度（归一化）

    bool check_speed_limit_ = false;
    bool result_inversekine_ = false;
    bool pass_first_point_check_ = false;

    double singularity_threshold_ = 0.004;

    int cur_path_buff_ = 0;
    std::vector<TrajectoryInterpolateSrtuct> traj_cache_;  //用过吗？是不是丢进去就能顺序执行？

    Json::Value plan_result_;
    carm::PosInformation last_pos_;
};