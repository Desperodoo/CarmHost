#pragma once

#include "abstract_dynamics.h"

namespace dynamics {

class SwSixDynamics : public AbstractDynamics {
public:
    SwSixDynamics(const std::string robot_name);
    virtual ~SwSixDynamics();

    /**
     * @brief 设置动力学模型基参数集
     * @param[in] base_inertial_params_sys
     * @return
     */
    virtual void setDynamicBaseParams(const std::vector<double>& dynamic_base_params_sys) override;

    /**
     * @brief 对成员变量resize
     * @return
     */
    virtual void initializeParamsSize() override;

    /**
     * @brief 从dynamics.yaml文件中读取参数
     * @return
     */
    virtual void loadParams() override;

    virtual Eigen::MatrixXd getOB(const std::vector<double>& joint_pos,
                                  const std::vector<double>& joint_vel,
                                  const std::vector<double>& joint_acc) override;

    virtual Eigen::MatrixXd getPayloadOB(const std::vector<double>& joint_pos,
                                         const std::vector<double>& joint_vel,
                                         const std::vector<double>& joint_acc) override;

private:
    /**
     * @brief 根据关节运动信息计算M矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateMassMat(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) override;

    /**
     * @brief 根据关节运动信息计算C矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateCentMat(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) override;

    /**
     * @brief 根据关节运动信息计算G矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateGravVec(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) override;

    /**
     * @brief 根据关节运动信息计算F矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculateFricVec(const Eigen::VectorXd& jnt_pos,
                                  const Eigen::VectorXd& jnt_vel,
                                  const Eigen::VectorXd& jnt_acc) override;

    /**
     * @brief 根据关节运动信息计算M矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculatePayloadMassMat(const Eigen::VectorXd& jnt_pos,
                                         const Eigen::VectorXd& jnt_vel,
                                         const Eigen::VectorXd& jnt_acc,
                                         int payload_idx) override;

    /**
     * @brief 根据关节运动信息计算C矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculatePayloadCentMat(const Eigen::VectorXd& jnt_pos,
                                         const Eigen::VectorXd& jnt_vel,
                                         const Eigen::VectorXd& jnt_acc,
                                         int payload_idx) override;

    /**
     * @brief 根据关节运动信息计算G矩阵
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual void calculatePayloadGravVec(const Eigen::VectorXd& jnt_pos,
                                         const Eigen::VectorXd& jnt_vel,
                                         const Eigen::VectorXd& jnt_acc,
                                         int payload_idx) override;

    /**
     * @brief 根据关节运动状态计算G矩阵用于拖动
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual Eigen::MatrixXd calculateDragGravVec(const Eigen::VectorXd& jnt_pos,
                                                 const Eigen::VectorXd& jnt_vel,
                                                 const Eigen::VectorXd& jnt_acc) override;

    /**
     * @brief 根据关节运动状态计算F矩阵用于拖动
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual Eigen::MatrixXd calculateDragFricVec(
            const Eigen::VectorXd& jnt_pos,
            const Eigen::VectorXd& jnt_vel,
            const Eigen::VectorXd& jnt_acc,
            const Eigen::VectorXd& jnt_vel_dead_zone,
            const Eigen::VectorXd& fric_coulomb_factor) override;

    /**
     * @brief 根据关节运动状态计算G矩阵用于拖动
     * @param[in] jnt_pos, in rad
     * @param[in] jnt_vel, in rad/s
     * @param[in] jnt_acc, in rad/s^2
     * @return
     */
    virtual Eigen::MatrixXd calculatePayloadDragGravVec(const Eigen::VectorXd& jnt_pos,
                                                        const Eigen::VectorXd& jnt_vel,
                                                        const Eigen::VectorXd& jnt_acc,
                                                        int payload_idx) override;

    void MF_ObMatrix(double QDP1,
                     double QDP2,
                     double QDP3,
                     double QDP4,
                     double QDP5,
                     double QDP6,
                     double QP1,
                     double QP2,
                     double QP3,
                     double QP4,
                     double QP5,
                     double QP6,
                     double q1,
                     double q2,
                     double q3,
                     double q4,
                     double q5,
                     double q6,
                     double GX,
                     double GY,
                     double GZ,
                     double R1,
                     double D3,
                     double D4,
                     double R4,
                     double R6,
                     double Ob[288]);
    void MF_ObMatrix_Payload(double QDP1,
                             double QDP2,
                             double QDP3,
                             double QDP4,
                             double QDP5,
                             double QDP6,
                             double QP1,
                             double QP2,
                             double QP3,
                             double QP4,
                             double QP5,
                             double QP6,
                             double q1,
                             double q2,
                             double q3,
                             double q4,
                             double q5,
                             double q6,
                             double GX,
                             double GY,
                             double GZ,
                             double R1,
                             double D3,
                             double D4,
                             double R4,
                             double R6,
                             double Ob[60]);

    void funcPayloadMlinearized(const double in1[28], double Mlinearized[36]);
    void funcPayloadClinearized(const double in1[28], double Clinearized[36]);
    void funcPayloadGlinearized(const double in1[28], double Glinearized[6]);

    std::array<double, 6> torque_constant_;
    std::array<double, 6> torque_offset_factor_;
};

}  // namespace dynamics