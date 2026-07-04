#pragma once

#include "carm_interpolator_abstract.h"
#include "error_monitor.h"
#include "param_config.h"

class PvtInterpolator : public InterpolatorAbstract {
public:
    PvtInterpolator();
    ~PvtInterpolator(){};

    virtual InterpolatorState init(MotionCommand& cmd) override;

    virtual InterpolatorState runOnline(carm::PosInformation& interpolatorPos) override;
    virtual void reset() override;

    void calQuinticCoefficients(double ps,
                                double vs,
                                double as,
                                double pe,
                                double ve,
                                double ae,
                                double t,
                                std::vector<double>& coef);

    void getQuinticDerivativeOne(const std::vector<double>& coef,
                                 double t,
                                 double& pos,
                                 double& vel);

private:
    struct PolyParams {
        std::vector<double> coef;  // 五次多项式系数

        // 默认构造函数
        PolyParams() = default;

        // 构造函数，使用指针初始化
        PolyParams(const std::vector<double>& c) { coef = c; }

        // 拷贝构造函数
        PolyParams(const PolyParams& p) = default;

        // 拷贝赋值运算符
        PolyParams& operator=(const PolyParams& p) = default;

        // 移动构造函数
        PolyParams(PolyParams&& p) = default;

        // 移动赋值运算符
        PolyParams& operator=(PolyParams&& p) = default;
    };

    struct PathData {
        MotionType type;
        std::vector<PVTPoint> pos;
        std::vector<PolyParams> poly_params;
        bool is_end;
        double current_time;
        double start_time;
        double total_time;
        double interplate_time;
        int segment_index;
        void init() {
            is_end = false;
            current_time = pos[0].time;
            start_time = pos[0].time;
            total_time = pos[pos.size() - 1].time;
            interplate_time = 0;
            segment_index = 0;
        }
    };

    struct PVTInterpolatorData {
        std::vector<PathData> path;
        std::vector<double> delta_time;
        std::vector<double> gripper_pos;
        std::vector<double> gripper_dis;
        bool gripper_linkage = false;
        void init() {
            for (int i = 0; i < path.size(); i++) {
                path[i].init();
            }
        }

        void next(double time_step) {
            for (int i = 0; i < path.size(); i++) {
                if (path[i].is_end) {
                    continue;
                }
                path[i].current_time += time_step;
                if (path[i].current_time > path[i].total_time + 0.5 * time_step) {
                    path[i].is_end = true;
                    continue;
                }
                for (int j = path[i].segment_index; j < path[i].pos.size() - 1; j++) {
                    if (path[i].current_time >= path[i].pos[j].time &&
                        path[i].current_time < path[i].pos[j + 1].time) {
                        path[i].segment_index = j;
                        path[i].start_time = path[i].pos[j].time;
                        path[i].interplate_time = path[i].current_time - path[i].start_time;
                        // minfo("inde is %d, start time is %f, interplate time is %f",
                        //   path[i].segment_index,
                        //   path[i].start_time,
                        //   path[i].interplate_time);
                        continue;
                    }
                    if (j == path[i].pos.size() - 2 &&
                        path[i].current_time >= path[i].pos[j + 1].time) {
                        path[i].interplate_time = path[i].current_time - path[i].start_time;
                    }
                }
            }
        }
        bool isFinished() {
            for (int i = 0; i < path.size(); i++) {
                if (!path[i].is_end) return false;
            }
            return true;
        }
    };

private:
    PVTInterpolatorData pvt_data_;

public:
    bool preCalPoints(const std::vector<PathData>& data_path,
                      std::vector<std::vector<int>>& out_limit_index);
};