
#pragma once

#include "types/trajectory_typedef.h"

/**
 * @brief  计算路径特征信息，支持MOVJ/L/C
 *
 * @param motion_type 指令类型(in)
 * @param firstPos 路径的起始点(in)
 * @param secPos 路径的中间点(in)
 * @param trdPos 路径的末端点(in)
 * @param outTraj 路径特征信息(out)
 * @return true 规划成功
 * @return false 规划失败
 */
bool generateBaseTrajectory(const MotionCommand& cmd, TrajectoryInterpolateSrtuct& outTraj);

bool generateToppTrajectory(const carm::PosInformation* k_ptr_dense_pos,
                            int pos_nbr,
                            double vel_per,
                            double acc_per,
                            const RobotConfigParam& k_robot_config,
                            double period,
                            TrajectoryInterpolateSrtuct& topp_traj);
/**
 * @brief  计算两段路径的贝塞尔曲线平滑路径，支持直线和圆弧的过渡
 *
 * @param(in) firstTraj 第一段路径信息
 * @param(in) secTraj 第二段路径信息
 * @param(out) transTraj 平滑路径特征信息及更新的第一二段路径信息
 */
void generateTransitionTrajectory(TrajectoryInterpolateSrtuct& firstTraj,
                                  TrajectoryInterpolateSrtuct& secTraj,
                                  TrajectoryInterpolateSrtuct& transTraj);

/**
 * @brief reQuinticCoefficients 重新计算五次样条曲线系数（减速至0）
 *
 * @param qCoef 五次样条曲线系数数组（in&out）
 * @param tStart 起始位置
 * @param tEnd 末端位置
 * @param totalTime 总时间
 */
void reQuinticCoefficients(std::array<double, 6>& qCoef,
                           double tStart,
                           double tEnd,
                           double totalTime);