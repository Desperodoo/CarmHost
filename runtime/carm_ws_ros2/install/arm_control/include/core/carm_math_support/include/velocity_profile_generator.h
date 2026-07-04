/**
 * @file velocity_profile_generator.h
 * @author nixiaowei (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2021-07-29
 *
 * @copyright Copyright (c) 2021
 *
 */
#pragma once
#include "types/trajectory_typedef.h"

/**
 * @brief getPosVelAcc 计算每个插补周期下的位置，速度，加速度
 *
 * @param data 规划好的doubleS数据结构体
 * @param cnt 插补周期数
 * @param pos 计算结果，位移
 * @param vel 计算结果，速度
 * @param acc 计算结果，加速度
 * @param step 插补周期
 * @return int
 */
int getPosVelAcc(const DoubleSStruct& data,
                 int cnt,
                 double& pos,
                 double& vel,
                 double& acc,
                 double step);
int getPosVelAcc(const DoubleSStruct& data,
                 double cur_t,
                 double& pos,
                 double& vel,
                 double& acc);
int calculateDoubleSProfile(double length,
                             double maxV,
                             double maxA,
                             double maxD,
                             double maxJ,
                             double period,
                             DoubleSStruct& data);
/**
 * @brief genrateDoubleS 计算首末速度为0的doubleS曲线参数
 *
 * @param length 路径长度
 * @param maxV 最大速度
 * @param maxA 最大加速度
 * @param maxJ 最大加加速度
 * @param period_ 插补周期
 * @param data doubleS数据结构体
 * @return int
 */
int genrateDoubleS(double length,
                   double maxV,
                   double maxA,
                   double maxJ,
                   double period_,
                   DoubleSStruct& data);
/**
 * @brief generatePauseProfile 计算减速至0的速度曲线参数（用于暂停）
 *
 * @param Pos 当前位置
 * @param vel 当前速度
 * @param Acc 当前加速度
 * @param Decmax 最大加速度
 * @param JerkMax 最大加加速度
 * @param tStep 插补周期
 * @param data doubleS数据结构体
 */
void generatePauseProfile(double Pos,
                          double vel,
                          double Acc,
                          double Decmax,
                          double JerkMax,
                          double tStep,
                          DoubleSStruct& data);
bool generateDoubleSProfileNoRounding(double displacement,
    double vs,
    double ve,
    double maxV,
    double maxA,
    double maxJ,
    double step,
    DoubleSStruct& data);
/**
 * @brief generateDoubleSProfile 首末速度不为0的速度规划(首末速度可为0)
 *
 * @param displacement 规划路径长度
 * @param vs 起始速度
 * @param ve 末端速度
 * @param maxV 最大规划速度限制
 * @param maxA 最大规划加速度限制
 * @param maxJ 最大规划加加速度限制
 * @param step 插补周期
 * @param data 七段S型doubleS数据，t，j，a，v，s
 * @attention
 * 该函数已对规划时间关于插补周期调整，可规划加减速模型：加速-匀速-减速，加速-匀速，匀速-减速，加速-减速，单调加速，单调减速
 */
bool generateDoubleSProfile(double displacement,
                            double vs,
                            double ve,
                            double maxV,
                            double maxA,
                            double maxJ,
                            double step,
                            DoubleSStruct& data);

/**
 * @brief  findMotionTimeWithPos 给定位移pos，找出该位置在doubleS曲线上对应的插补时间
 *
 * @param pos 插补位置
 * @param md doubl插补时间
 * @attention 返回-1时表示找不到对应的时间
 */
double findMotionTimeWithPos(double pos, DoubleSStruct& md, double period);

/**
 * @brief  setDoubleSStart 设置doubleS数据结构体位移的起始位置
 *
 * @param data doubleS数据结构体
 * @param startPos 起始位置
 */
void setDoubleSStart(DoubleSStruct& data, double startPos);