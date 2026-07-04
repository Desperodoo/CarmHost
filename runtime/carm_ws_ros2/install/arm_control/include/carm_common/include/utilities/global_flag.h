#pragma once

#include <array>
#include <vector>
#include <functional>

namespace carm
{
    #define CARM_FLAG_MAX_SIZE 32

    class GlobalFlagManger
    {
    public:
        GlobalFlagManger()
        {
        }
        ~GlobalFlagManger() {}

        static GlobalFlagManger &getInstance()
        {
            static GlobalFlagManger g;
            return g;
        }
        void registerFlagChangeCallback(std::function<void(int, int)> func)
        {
            flag_change_callback_.push_back(func);
        }
        int setFlag(int index, int value){
            if(index < 0 || index >= CARM_FLAG_MAX_SIZE){
                return -1;
            }
            int ret = 0;
            if(value != flag_array_[index]){
                ret = 1;
            }
            flag_array_[index] = value;
            if(ret == 1){
                for(auto& func : flag_change_callback_){
                    if(func)
                        func(index, value);
                }
            }
            return ret;
        }
        int getFlag(int index){
            if(index < 0 || index >= CARM_FLAG_MAX_SIZE){
                return -1;
            }
            return flag_array_[index];
        }
        const std::array<int, CARM_FLAG_MAX_SIZE>& getAllFlags(){
            return flag_array_;
        }
    private:
        std::array<int, CARM_FLAG_MAX_SIZE> flag_array_;

        std::vector<std::function<void(int, int)>> flag_change_callback_;

    };
}
#define flag_manager_global carm::GlobalFlagManger::getInstance()