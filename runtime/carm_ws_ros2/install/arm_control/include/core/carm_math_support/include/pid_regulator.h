#pragma once

#include "types/macro_define.h"

struct PIDUnit{
    bool is_set = false;
    double max = DOUBLE_MAX, min = DOUBLE_MIN;
    double kp = 0, ki = 0, kd = 0;

    void setParameter ( double _kp, double _ki, double _kd, double _max, double _min ) {
        kp = _kp;
        ki = _ki;
        kd = _kd;
        max = _max;
        min = _min;
        is_set = true;
    }
    void setLimit ( double _max, double _min ) {
        max = _max;
        min = _min;
    }
    PIDUnit& operator=(const PIDUnit& that){
        kp = that.kp;
        ki = that.ki;
        kd = that.kd;
        max = that.max;
        min = that.min;
        is_set = that.is_set;
        return *this;
    }
};

struct PIDCache {
    double integral = 0;
    double err = 0;
    void reset() {
        integral = 0;
        err = 0;
    }
};

struct PIDRegulator {
private:
    double abs_max_vel = 10;
    double jerk = 0, acc = 0, vel = 0, pos = 0;
    double vel_ref = 0, acc_ref = 0;
    double vel_max, vel_min;
    bool is_paused = false;
public:
    PIDUnit  pos_pid, vel_pid, acc_pid;
    PIDCache pos_pid_data, vel_pid_data, acc_pid_data;
public:
    PIDRegulator();
    PIDRegulator(const PIDUnit& pos, const PIDUnit& vel, const PIDUnit& acc);
    ~PIDRegulator();
    void setDefault();
    void reset();
    void init(double p, double v, double a, double j);
    bool isStopped();

    double update(double pos_ref, double step);
    double evaluate(double pos_ref, double step);
};