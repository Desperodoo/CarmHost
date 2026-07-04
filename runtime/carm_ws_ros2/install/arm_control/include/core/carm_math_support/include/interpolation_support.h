/**
 * @file interpolation_support.h
 * @author nixiaowei (you@domain.com)
 * @brief 插补计算与底层实现的流程调度
 * @version 0.1
 * @date 2021-07-29
 *
 * @copyright Copyright (c) 2021
 *
 */
#pragma once
#include "types/trajectory_typedef.h"

bool trajectoryInterpolating(const double pathPos,
                             const double pathVel,
                             const double pathAcc,
                             const double cur_sec,
                             int axisDof,
                             TrajectoryInterpolateSrtuct& path,
                             carm::PosInformation& interpolatePos);