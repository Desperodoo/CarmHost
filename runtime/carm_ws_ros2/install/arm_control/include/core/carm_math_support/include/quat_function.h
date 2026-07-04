/**
 * @file quat_function.h
 * @author nixiaowei (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2021-07-29
 *
 * @copyright Copyright (c) 2021
 *
 */

#ifndef QUATFUNCTION_H
#define QUATFUNCTION_H

#include <math.h>
#include <string.h>

#include <array>
#include <vector>

#define qPow2(a) ((a) * (a))

using std::vector;
/******规定：准寻ros标准，采用 xyzw 四元素排序 */
/**
 * @brief reverseQuat 将四元数取反
 *
 * @param q 四元数
 */
void reverseQuat(std::array<double, 4>& q);
/**
 * @brief InvUnitQua 四元素逆
 *
 * @param q 四元数
 */
void InvUnitQuat(std::array<double, 4>& q);
/**
 * @brief InnormalizeQuatvUnitQua 四元素取模
 *
 * @param q 四元数
 */
void normalizeQuat(std::array<double, 4>& q);
/**
 * @brief 判断四元数是否需要取反，原则为与相邻四元数旋转角小于180度
 *
 * @param q1 第一个四元数
 * @param q2 第二个四元数
 * @return true 取反
 * @return false 不取反
 */
bool isReverseQuat(const std::array<double, 4>& q1, std::array<double, 4>& q2);
/**
 * @brief 四元素乘法，叠加
 *
 * @param q1 第一个四元数
 * @param q2 第二个四元数
 * @return q 四元素
 */
void MultiplyQuat(const std::array<double, 4>& q1,
                  const std::array<double, 4>& q2,
                  std::array<double, 4>& q);
/**
 * @brief  slerpInterpolation 球面线性插值
 *
 * @param p 第一个四元数
 * @param q 第二个四元数
 * @param t 插补节点
 * @param qs 插补四元数
 */
void slerpInterpolation(const std::array<double, 4>& p,
                        const std::array<double, 4>& q,
                        double t,
                        std::array<double, 4>& qs);
/**
 * @brief 四元素作差，求差
 *
 * @param q1 第一个四元数
 * @param q2 第二个四元数
 * @param q 轴角：x y z theta
 */
void calcAxisDiff(const std::array<double, 4>& q1,
                  const std::array<double, 4>& q2,
                  std::array<double, 4>& ql);
/**
 * @brief 将四元数转为轴角表达方式
 *
 * @param q 四元数
 * @param a 轴角
 */
void quat2AxisAngle(const std::array<double, 4>& q, std::array<double, 4>& a);

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////下面的还没验证////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

/**
 * @brief exp4Quat 四元数的指数运算，结果仍为四元数
 *
 * @param quat 用于存放指数运算的四元数结果
 * @param q 原四元数
 * @param val 指数
 */
void exp4Quat(std::array<double, 4>& quat, std::array<double, 4>& q, double val);

/**
 * @brief log4Quat 四元数的对数运算，结果仍为四元数
 *
 * @param quat 用于存放指数运算的四元数结果
 * @param q 原四元数
 */
void log4Quat(std::array<double, 4>& quat, std::array<double, 4>& q);

/**
 * @brief calQuatIntplate 计算插补的四元数，用于计算一个插补四元数
 *
 * @param ut 当前姿态节点
 * @param qcontrol 当前姿态插补所用到的控制点(4*4)
 * @param quat 插补的四元数(out)
 */
void calQuatIntplate(double ut,
                     const std::array<std::array<double, 4>, 4>& qcontrol,
                     std::array<double, 4>& quat);

/**
 * @brief calQuatIntplate 计算插补的四元数，用于计算插补四元数,一二阶导数
 *
 * @param ut 当前姿态节点
 * @param qcontrol 当前姿态插补所用到的控制点(4*4, in)
 * @param quat 插补的四元数(3*4,out)
 * @param n 求解阶数
 */
void calQuatIntplate(double ut,
                     const std::array<std::array<double, 4>, 4>& qcontrol,
                     std::array<std::array<double, 4>, 4>& quat,
                     int n);
/**
 * @brief  intplat4Quat 四次四元数样条插补子函数
 *
 * @param qcontrol 控制点（4*4）
 * @param base0 一阶样条基
 * @param base1 二阶样条基
 * @param base2 三阶样条基
 * @param base3 四阶样条基
 * @param n 阶数
 * @param quat 插补四元数（3*4）
 */
void intplat4Quat(const std::array<std::array<double, 4>, 4>& qcontrol,
                  const std::array<double, 4>& base0,
                  const std::array<double, 4>& base1,
                  const std::array<double, 4>& base2,
                  const std::array<double, 4>& base3,
                  int n,
                  std::array<std::array<double, 4>, 4>& quat);
/**
 * @brief  intplat4Quat 四次四元数样条插补子函数
 *
 * @param qcontrol 控制点（4*4）
 * @param base 样条基
 * @param quat 插补四元数
 */
void intplat4Quat(const std::array<std::array<double, 4>, 4>& qcontrol,
                  const std::array<double, 4>& base,
                  std::array<double, 4>& quat);
/**
 * @brief  calQuatVelAcc 计算四次四元数样条曲线在节点处的速度和加速度
 *
 * @param ut 节点参量
 * @param qcontrol 样条四元数控制点
 * @param quat 四元数/速度/加速度
 * @param udot 节点一二阶矢量
 * @param n 阶数
 */
void calQuatVelAcc(double ut,
                   const std::array<std::array<double, 4>, 4>& qcontrol,
                   std::array<std::array<double, 4>, 4>& quat,
                   double* udot,
                   int n);
/**
 * @brief  getQuarticQuatSplineAngle 计算四次四元数样条曲线角度
 *
 * @param a 区间下限
 * @param b 区间上限
 * @param qc 控制点
 * @param err_ 误差
 * @return double 角度
 */
double getQuarticQuatSplineAngle(double a,
                                 double b,
                                 const std::array<std::array<double, 4>, 4>& qctrl,
                                 double err_);
/**
 * @brief simpson4QuatCurve 使用辛普森积分计算四次四元数样条曲线角度
 *
 * @param a 区间下限
 * @param b 区间上限
 * @param n 阶数
 * @param qctrl 控制点
 * @return double 角度
 */
double simpson4QuatCurve(double a,
                         double b,
                         int n,
                         const std::array<std::array<double, 4>, 4>& qctrl);

/**
 * @brief  quatSlerp 四元数球面线性插值
 *
 * @param p 第一个四元数
 * @param q 第二个四元数
 * @param t 节点参数
 * @param qout 插补四元数或一阶导数
 * @param  mode 阶数，默认值为0，输入1可求一阶导数
 */
void quatSlerp(const std::array<double, 4>& p,
               const std::array<double, 4>& q,
               double t,
               std::array<double, 4>& qout,
               int mode = 0);
/**
 * @brief  simpson4Slerp 辛普森积分计算球面线性插值角度
 *
 * @param a 区间下限
 * @param b 区间上限
 * @param qs 第一个四元数
 * @param qe 第二个四元数
 * @param err_ 误差精度
 * @return double 角度
 */
double simpson4Slerp(double a,
                     double b,
                     const std::array<double, 4>& qs,
                     const std::array<double, 4>& qe,
                     double err_);
/**
 * @brief impson4Slerp 辛普森积分计算球面线性插值角度
 *
 * @param a 区间下限
 * @param b 区间上限
 * @param n 迭代次数
 * @param qs 第一个四元数
 * @param qe 第二个四元数
 * @return double 角度
 */
double simpson4Slerp(double a,
                     double b,
                     int n,
                     const std::array<double, 4>& qs,
                     const std::array<double, 4>& qe);
/**
 * @brief calBase4Quat 计算4次样条基
 *
 * @param base 用于存放样条基计算结果(1*4,out)
 * @param u 当前插补位置的姿态节点矢量(1*4,in)
 */
void calBase4Quat(std::array<double, 4>& base, const std::array<double, 5>& u);

/**
 * @brief calBase4Quat 计算4次样条基以及其一二阶导数对应的样条基
 *
 * @param base 用于存放样条基计算结果
 * @param ut 当前插补位置的姿态节点
 * @param type
 * @attention
 * 调用者根据需要进行选择，0表示四次样条基，1表示3次样条基，2表示2次样条基
 */
void calBase4Quat(std::array<double, 4>& base, double ut, int type);

/**
 * @brief cal5TimesBase4Quat 计算5次样条基以及其一二三阶导数对应的样条基
 *
 * @param base 用于存放样条基计算结果1*4(out)
 * @param u 当前插补位置的姿态节点
 * @param type 阶数
 * @attention
 * 计算的阶数，调用者根据需要进行选择，0表示5次样条基，1表示4次样条基，2表示3次样条基
 */
void cal5TimesBase4Quat(std::array<double, 4>& base, double u, int type);
/**
 * @brief  getRotationMatrix 计算单轴旋转矩阵
 *
 * @param angle 旋转角度
 * @param axisIndex 轴索引号
 * @param rotMat 旋转矩阵（1*9）
 */
void getRotationMatrix(const double angle, int axisIndex, double* rotMat);
/**
 * @brief  eulerXYZ2Rot XYZ欧拉角转旋转矩阵
 *
 * @param xyz XYZ欧拉角
 * @param rotMat 旋转矩阵
 */
void eulerXYZ2Rot(const double* xyz, double* rotMat);
/**
 * @brief eulerZYX2Rot  ZYX欧拉角转旋转矩阵
 *
 * @param zyx ZYX欧拉角
 * @param rotMat 旋转矩阵
 */
void eulerZYX2Rot(const double* zyx, double* rotMat);
/**
 * @brief  rot2EulerXYZ 旋转矩阵转XYZ欧拉角
 *
 * @param rot 旋转矩阵
 * @param euler XYZ欧拉角
 */
void rot2EulerXYZ(const double* rot, double* euler);
/**
 * @brief  rot2EulerZYX 旋转矩阵转ZYX欧拉角
 *
 * @param rot 旋转矩阵
 * @param euler ZYX欧拉角
 */
void rot2EulerZYX(const double* rot, double* euler);
/**
 * @brief eulerXYZ2Quat  XYZ欧拉角转四元数
 *
 * @param euler XYZ欧拉角
 * @param quat 四元数
 * @attention [cx, sx,0,0] *
 * [cy,0,sy,0]*[cz,0,0,sz],以w,x,y,z顺序存储，与Eigen的x,y,z,w顺序区别
 */
void eulerXYZ2Quat(const std::array<double, 3>& euler, std::array<double, 4>& quat);
void eulerXYZ2Quat(const std::vector<double>& euler, std::array<double, 4>& quat);
/**
 * @brief  eulerZYX2Quat ZYX欧拉角转四元数
 *
 * @param euler ZYX欧拉角
 * @param quat 四元数
 */
void eulerZYX2Quat(const std::array<double, 3>& euler, std::array<double, 4>& quat);
/**
 * @brief  quat2Rot 四元数转旋转矩阵
 *
 * @param quat 四元数
 * @param rot 旋转矩阵
 */
void quat2Rot(const double* quat, double* rot);
/**
 * @brief  quat2EulerXYZ 四元数转欧拉角XYZ
 *
 * @param quat 四元数
 * @param euler XYZ欧拉角
 */
void quat2EulerXYZ(const std::array<double, 4>& quat, std::array<double, 3>& euler);
/**
 * @brief  quatVel2EulerVel 四元数速度转ZYX欧拉角速度，用于欧拉角样条拟合
 *
 * @param euler ZYX欧拉角
 * @param w_t 旋转速度
 * @param acc_t 旋转加速度
 * @param velo 欧拉角微分
 * @param acc 欧拉角二阶微分
 */
void quatVel2EulerVel(const std::array<double, 3>& eular,
                      const std::array<double, 3>& w_t,
                      const std::array<double, 3>& acc_t,
                      std::array<double, 3>& velo,
                      std::array<double, 3>& acc);
/**
 * @brief  quatVel2EulerXYZVel 四元数速度转XYZ欧拉角速度，用于欧拉角样条拟合
 *
 * @param euler XYZ欧拉角
 * @param w_t 旋转速度
 * @param acc_t 旋转加速度
 * @param velo 欧拉角微分
 * @param acc 欧拉角二阶微分
 */
void quatVel2EulerXYZVel(const std::array<double, 3>& eular,
                         const std::array<double, 3>& w_t,
                         const std::array<double, 3>& acc_t,
                         std::array<double, 3>& velo,
                         std::array<double, 3>& acc);
#endif  // QUATFUNCTION_H
