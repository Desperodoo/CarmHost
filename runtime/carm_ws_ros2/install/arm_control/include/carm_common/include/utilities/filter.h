#pragma once

#include <Eigen/Geometry>
#include <deque>

namespace carm {

class LowPassFilter {
private:
    /** \brief 计算因子 */
    double rc_;

    /** \brief 输入数据更新周期 */
    double dt_;

    /** \brief 计算因子 */
    double alpha_;

    /** \brief 滤波后数据，上一个时刻的数据 */
    Eigen::VectorXd output_;

    bool init_ = true;

public:
    LowPassFilter() = default;
    LowPassFilter(const unsigned int dof, const double cutoff_freq, const double fs);
    virtual ~LowPassFilter();

    /**
     * @brief 对原始关节向量数据进行低通滤波，得到滤波后的数据作为返回值输出
     * @param[in] input, 当前输入的数据
     * @return 滤波后的数据 output = output + k * (input - output)
     * output : y_last, input : y
     */
    const Eigen::VectorXd update(const Eigen::VectorXd input);

    void reset();
};

class CartesianPoseLowPassFilter {
private:
    /** \brief 计算因子 */
    double rc_;

    /** \brief 输入数据更新周期 */
    double dt_;

    /** \brief 计算因子 */
    double alpha_;

    /** \brief 滤波后数据，上一个时刻的数据 */
    Eigen::Matrix4d output_;

public:
    CartesianPoseLowPassFilter() = default;
    CartesianPoseLowPassFilter(const unsigned int dof, const double cutoff_freq, const double fs);
    virtual ~CartesianPoseLowPassFilter();

    /**
     * @brief 对姿态数据进行低通滤过，姿态表示成齐次矩阵
     *
     * @param input
     * @return const Eigen::Matrix4d
     */
    const Eigen::Matrix4d update(const Eigen::Matrix4d input);
};

class RMSFilter {
private:
    /** \brief 数据池当前指针 */
    unsigned int idx_;

    /** \brief 可视窗口长度 */
    unsigned int horizon_span_;

    /** \brief 历史数据池 */
    Eigen::MatrixXd rms_buffer_;

    /** \brief 滤波后数据 */
    Eigen::VectorXd output_;

public:
    RMSFilter() = default;
    RMSFilter(unsigned int horizon_span, unsigned int dof);
    virtual ~RMSFilter();

    /**
     * @brief 对原始数据进行RMS滤波，得到滤波后的数据作为返回值输出
     * @param[in] input, 原始数据
     * @return 滤波后的数据
     */
    const Eigen::VectorXd update(const Eigen::VectorXd input);

    void reset();
};

class FakeZeroDelayLowPassFilter {
private:
    /** \brief 输入数据更新周期 */
    double dt_;

    /** \brief 滤波后数据，上一个时刻的数据 */
    Eigen::VectorXd output_;

    Eigen::VectorXd error_last_;

    Eigen::VectorXd x2_;

    double kp_;
    double kd_;

    bool init_ = true;

public:
    FakeZeroDelayLowPassFilter() = default;
    FakeZeroDelayLowPassFilter(const unsigned int dof,
                               const double cutoff_freq,
                               const double fs,
                               const double kk);
    virtual ~FakeZeroDelayLowPassFilter();

    /**
     * @brief 对原始关节向量数据进行低通滤波，得到滤波后的数据作为返回值输出
     * @param[in] input, 当前输入的数据
     * @return 滤波后的数据 output = output + k * (input - output)
     * output : y_last, input : y
     */
    const Eigen::VectorXd update(const Eigen::VectorXd input);

    void reset();
};

class StandardDeviationOutlierFilter {
private:
    std::deque<double> data_deque_;
    int window_length_;
    double std_dev_amp_;
    double output_last_;

public:
    StandardDeviationOutlierFilter() = default;
    StandardDeviationOutlierFilter(int window_length, double std_dev_amp)
            : window_length_(window_length), std_dev_amp_(std_dev_amp){};
    ~StandardDeviationOutlierFilter(){};

    double update(double input);

    void reset();
};

}  // namespace carm
