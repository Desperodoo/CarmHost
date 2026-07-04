#pragma once

namespace carm{
    class CarmDataListener{
    public:
        virtual void onRecieveCarmData(const std::string& carm_data) = 0;
    };
}