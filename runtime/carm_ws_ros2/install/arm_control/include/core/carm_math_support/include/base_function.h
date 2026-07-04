/**
 * @file base_function.h
 * @author nixiaowei
 * @brief
 * @version 0.1
 * @date 2021-07-29
 *
 * @copyright Copyright (c) 2021
 *
 */
#pragma once
#include <array>
#include <cmath>
#include <vector>

#define CARM_EPS 1e-12
#define DOUBLE_MAX 1e10
#define power2(a) (a * a)
#define power3(a) (a * a * a)

/**
 * @brief  getBezierPoint 计算贝塞尔样条曲线上的插补点
 *
 * @param a0 贝塞尔样条曲线系数
 * @param a1 贝塞尔样条曲线系数
 * @param a2 贝塞尔样条曲线系数
 * @param a3 贝塞尔样条曲线系数
 * @param a4 贝塞尔样条曲线系数
 * @param a5 贝塞尔样条曲线系数
 * @param tt 插补节点
 * @param mode 阶数
 * @param xyz 插补点（3*3，包含一二阶导数）
 */
void getBezierPoint(const std::array<double, 3>& a0,
                    const std::array<double, 3>& a1,
                    const std::array<double, 3>& a2,
                    const std::array<double, 3>& a3,
                    const std::array<double, 3>& a4,
                    const std::array<double, 3>& a5,
                    double tt,
                    int mode,
                    double (*xyz)[3]);
/**
 * @brief  calQuinticCoefficients 计算5次样条曲线系数
 *
 * @param ps 起始点坐标
 * @param vs 起始一阶导数
 * @param as 起始二阶
 * @param pe 终点坐标
 * @param ve 终点一阶
 * @param ae 终点二阶
 * @param t 总的时间
 * @param coef 样条系数
 */
void calQuinticCoefficients(double ps,
                            double vs,
                            double as,
                            double pe,
                            double ve,
                            double ae,
                            double t,
                            std::array<double, 6>& coef);
/**
 * @brief  getQuinticDerivativeOne 计算五次样条曲线插补点及一二阶导数
 *
 * @param coef 系数
 * @param u 节点参数
 * @param order 阶数
 * @param res 结果
 */
void getQuinticDerivativeOne(const std::array<double, 6>& coef, double u, int order, double& res);
std::array<double, 3> crossProduct(const std::array<double, 3>& a, const std::array<double, 3>& b);
void calCubicCoefficients(double ps,
                          double vs,
                          double pe,
                          double ve,
                          double t,
                          std::array<double, 4>& coef);
void getCubicDerivativeOne(const std::array<double, 4>& coef, double u, int order, double& res);
/**
 * @brief  calArcCoodinate 计算圆弧平面坐标系
 *
 * @param kFirstPt 第一个点
 * @param kSecondPt 第二个点
 * @param kCenter 圆心
 * @param u 坐标系方向矢量
 * @param v 坐标系方向矢量
 * @param w 坐标系方向矢量
 * @param radius 起点圆半径
 * @param spiral_length 螺旋线
 */
int calArcCoodinate(const std::vector<double>& fst_pos,
                    const std::vector<double>& sec_pos,
                    const std::array<double, 3>& center,
                    std::array<double, 3>& u,
                    std::array<double, 3>& v,
                    std::array<double, 3>& w,
                    double& radius,
                    double& spiral_length);
/**
 * @brief calArcCenter 计算圆心坐标
 *
 * @param kFirstPt 第一个点
 * @param kSecondPt第二个点
 * @param kThirdPt第三个点
 * @param center 圆心坐标
 * @return int 返回-1则表示计算失败，0表示成功
 */
int calArcCenter(const std::vector<double>& fst_pos,
                 const std::vector<double>& sec_pos,
                 const std::vector<double>& trd_pos,
                 std::array<double, 3>& center);

/**
 * @brief vecMirror 向量镜像
 *
 * @param mirror_vec 镜子向量
 * @param vec 被镜像向量
 * @return int 返回-1则表示计算失败，0表示成功
 */
void vecMirror(const std::array<double, 3>& mirror_vec, std::array<double, 3>& vec);

/**
 * @brief simpson4QuinticCurve 使用辛普森积分计算五次样条曲线长度
 *
 * @param a 区间下限
 * @param b 区间上限
 * @param m 离散份数
 * @param a1 样条系数
 * @param a2样条系数
 * @param a3样条系数
 * @param a4样条系数
 * @param a5样条系数
 * @return double 长度
 */
double simpson4QuinticCurve(double a,
                            double b,
                            int m,
                            double a1[3],
                            double a2[3],
                            double a3[3],
                            double a4[3],
                            double a5[3]);
/**
 * @brief calCubicEq 一元三次函数求根
 *
 * @param a 一元三次函数3次元系数
 * @param b一元三次函数2次元系数
 * @param c一元三次函数1次元系数
 * @param d一元三次函数常量系数
 * @param vup 求根区间上限
 * @param vdown 求根区间下限
 * @return double 根
 */
double calCubicEq(double a, double b, double c, double d, double vup, double vdown);