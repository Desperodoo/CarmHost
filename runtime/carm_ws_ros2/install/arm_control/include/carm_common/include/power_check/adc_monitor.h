#ifndef ADC_MONITOR_H
#define ADC_MONITOR_H

#include <atomic>
#include <fstream>
#include <functional>
#include <string>
#include <thread>

class ADCMonitor {
public:
    using VoltageCallback = std::function<void(double voltage)>;

    ADCMonitor(const std::string& device_path = "/sys/bus/iio/devices/iio:device0/in_voltage6_raw");
    ~ADCMonitor();

    bool initialize();
    void startMonitoring(int interval_ms = 100);
    void stopMonitoring();
    void setVoltageCallback(VoltageCallback callback);
    bool readVoltage(double& voltage);

    bool isMonitoring() const { return monitoring_; }

private:
    void monitoringLoop();

    std::string device_path_;
    std::atomic<bool> monitoring_{false};
    std::atomic<bool> stop_requested_{false};
    std::thread monitor_thread_;
    VoltageCallback voltage_callback_;
    int scale_numerator_;
    int scale_denominator_;
    int offset_;
};

#endif