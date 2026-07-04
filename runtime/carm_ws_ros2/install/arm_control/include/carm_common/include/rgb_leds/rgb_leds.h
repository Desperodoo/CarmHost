#pragma once
#include <cstdint>
#include <string>

class RgbLed {
public:
    RgbLed(const std::string& red = "red-led",
           const std::string& green = "green-led",
           const std::string& blue = "blue-led");

    void red(uint8_t v);
    void green(uint8_t v);
    void blue(uint8_t v);

    void rgb(uint32_t hex);

    void on() { rgb(0xFFFFFF); }
    void off() { rgb(0x000000); }

    void redOn() {
        off();
        red(255);
    }
    void greenOn() {
        off();
        green(255);
    }
    void blueOn() {
        off();
        blue(255);
    }
    void yellow() {
        off();
        red(255);
        green(255);
    }
    void allOff() { off(); }

    void redBlink(unsigned ms = 500);
    void greenBlink(unsigned ms = 500);
    void blueBlink(unsigned ms = 500);
    void stopRedBlink();
    void stopGreenBlink();
    void stopBlueBlink();
    void stopAllBlink();

    ~RgbLed();

private:
    class Impl;
    Impl* impl;
};
