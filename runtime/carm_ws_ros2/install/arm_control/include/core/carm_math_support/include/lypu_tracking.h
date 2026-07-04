#pragma once
#include <cmath>
#include <cstdio>
#include <vector>

// lypu稳定性跟踪法
struct trackingVariables {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    trackingVariables operator*(const double& k) const {
        trackingVariables tv;
        tv.x = this->x * k;
        tv.y = this->y * k;
        tv.z = this->z * k;
        return tv;
    }
    trackingVariables operator-(const trackingVariables& e) const {
        trackingVariables tv;
        tv.x = this->x - e.x;
        tv.y = this->y - e.y;
        tv.z = this->z - e.z;
        return tv;
    }
    trackingVariables operator+(const trackingVariables& e) const {
        trackingVariables tv;
        tv.x = this->x + e.x;
        tv.y = this->y + e.y;
        tv.z = this->z + e.z;
        return tv;
    }
    double norm() const { return sqrt(x * x + y * y + z * z); }
};
// 跟踪方式：
/*
 * e : 位置误差项，ek : 误差项系数
 * v : 末端速度状态，vk : 末端状态项系数
 * 求速度跟踪目标
 * v_tar = sum(e*ek, ...) + cos(|e|/|p1-p0|)*v*vk
 * 求加速度平滑并限幅,外面限幅,输出不限制
 * a = limit(v_tar - v_cur)
 */
class LYPUTracking {
private:
    // 参数
    std::vector<double> error_k_;  // ek 误差权重
    double velocity_k_;            // vk 末端状态权重系数
    double target_limit_;

public:
    trackingVariables LYPU_3D(const trackingVariables& current_value,
                              const trackingVariables& target_value,
                              const trackingVariables& last_value,
                              const trackingVariables& end_vel,
                              const trackingVariables& cur_vel);

    double LYPU(double current_value,
                double target_value,
                double last_value,
                double end_vel,
                double cur_vel);
    void setParam(std::vector<double> error_k, double velocity_k, double limit) {
        error_k_ = error_k;
        velocity_k_ = velocity_k;
        target_limit_ = limit;
    }
    LYPUTracking();
    ~LYPUTracking();
};
