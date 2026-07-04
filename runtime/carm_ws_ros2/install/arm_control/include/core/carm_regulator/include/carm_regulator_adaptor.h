#pragma once

#include <map>

#include "external_speed_regulator.h"
#include "external_stop_regulator.h"
/************************
 * AdaptorManager 多机多个调节器
 * |
 * Adaptor  统一访问接口，批处理接口
 * |
 * 多个调节种类:speed,stop,互相相乘得到最后的调节参数
 ************************/
namespace carm {
class CarmRegulatorAdaptor {
public:
    CarmRegulatorAdaptor();
    ~CarmRegulatorAdaptor() {}
    // 为什么这里有一个单例？
    static CarmRegulatorAdaptor& getInstance() {
        static CarmRegulatorAdaptor r;
        return r;
    }
    // 设置：回调设置函数
    void assignRegulator(const std::string& id, std::shared_ptr<RegulatorAbstract> regulator) {
        regulator_map_[id] = regulator;
    }
    void registerFactorListener(std::function<void(double)> func);
    double getFactor() const {
        double fac = 1.0;
        for (const auto& param : regulator_map_) {
            fac *= param.second->getFactor();
        }
        return fac;
    }
    // 设置几个循环后达到目标点，可以随时被更新，只是跟踪作用
    void setTarget(std::string id, double target_factor, int step_to_target);
    // 用于更新减速机制，因为有设置缓停
    void update();
    // 外部设置透传接口
    void setSpeedLevel(double speed_level, int response_level) {
        external_set_speed_->setSpeedLevel(speed_level, response_level);
    }
    void stop_down(StopID sig, int stop_step) { external_stop_->stop_down(sig, stop_step); }
    void start_up(int start_step) { external_stop_->start_up(start_step); }
    StopID getStopStatue() { return external_stop_->getStopStatue(); }

private:
    // 回调函数列表，用于及时将调节参数设置到函数，并且获取总减速
    std::map<std::string, std::shared_ptr<RegulatorAbstract>> regulator_map_;
    // 批量设置函数
    std::vector<std::function<void(double)>> factor_listeners_;
    // 外部接口初始化
    std::shared_ptr<ExternalSpeedRegulator> external_set_speed_ = nullptr;
    std::shared_ptr<ExternalStopRegulator> external_stop_ = nullptr;
};

// 应对多机，多个调节器
class CarmRegulatorAdaptorManager {
private:
    std::vector<std::shared_ptr<CarmRegulatorAdaptor>> regulator_adaptor_list_;

public:
    static CarmRegulatorAdaptorManager& getInstance() {
        static CarmRegulatorAdaptorManager instance;
        return instance;
    }
    void assignAdaptor(int number) {
        regulator_adaptor_list_.resize(number);
        minfo("assign regulator adaptor %d", regulator_adaptor_list_.size());
        for (int i = 0; i < number; i++) {
            regulator_adaptor_list_[i] = std::make_shared<CarmRegulatorAdaptor>();
        }
    }
    std::shared_ptr<CarmRegulatorAdaptor> operator[](int index) {
        return regulator_adaptor_list_[index];
    }
    std::shared_ptr<CarmRegulatorAdaptor> getAdaptor(int index) {
        // minfo("get regulator adaptor %d, size %d", index, regulator_adaptor_list_.size());
        return regulator_adaptor_list_[index];
    }
    void update() {
        for (auto& adaptor : regulator_adaptor_list_) {
            adaptor->update();
        }
    }
};
}  // namespace carm

#define regulator_manager_global carm::CarmRegulatorAdaptorManager::getInstance()