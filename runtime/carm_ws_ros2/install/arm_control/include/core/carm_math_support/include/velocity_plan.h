/**
 * @file velocity_plan.h
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2021-07-29
 *
 * @copyright Copyright (c) 2021
 *
 */

#pragma once

#include "base_function.h"
#include "types/trajectory_typedef.h"
#include "velocity_profile_generator.h"

/**
 * @brief  velocityLookAhead 基于路径长度的速度前瞻
 *
 * @param planTrajectory vector队列，未确定首末速度(in&out)
 * @param period 插补周期
 * @param iter_flag true时计算所有路径
 */
bool velocityLookAhead(std::vector<TrajectoryInterpolateSrtuct>& planTrajectory,
                       std::vector<MotionDynamic>& dynInfo,
                       double period,
                       bool iter_flag = false);
/**
 * @brief  velocityPlanning doubleS 速度规划
 *
 * @param planTrajectory 一段路径
 * @param period 插补周期
 */
bool velocityPlanning(TrajectoryInterpolateSrtuct& planTrajectory, double period);
/**
 * @brief
 * normalizeMotionDynamic归一化速度参数，选取各维度运动时间最长的作为归一化参考对象
 *
 * @param path 一段路径信息
 * @param robotParam 机器人参数配置
 */
bool normalizeMotionDynamic(TrajectoryInterpolateSrtuct& path, const RobotConfigParam& robotParam);
/**
 * @brief  normalizeVertexVel 单位化端点速度
 *
 * @param path 一段路径信息
 * @param ve 速度
 * @param u 0为起始端，1为末端
 */
void normalizeVertexVel(TrajectoryInterpolateSrtuct& path, double& ve, double u);
/**
 * @brief  restoreVertexVel 还原单位化速度为原始速度
 *
 * @param path 一段路径信息
 * @param ve 速度
 * @param u 0为起始端，1为末端
 */
void restoreVertexVel(TrajectoryInterpolateSrtuct& path, double& ve, double u);
/**
 * @brief  generateEulerTransition 生成贝塞尔平滑路径的欧拉角五次样条曲线
 *
 * @param firstTraj 第一段路径
 * @param secTraj 第二段路径
 * @param transTraj 贝塞尔路径
 */
void generateEulerTransition(TrajectoryInterpolateSrtuct& firstTraj,
                             TrajectoryInterpolateSrtuct& secTraj,
                             TrajectoryInterpolateSrtuct& transTraj);