#pragma once


#include "regulator_abstract.h"

namespace carm{
    class ExternalSpeedRegulator : public RegulatorAbstract{
    public:
        ExternalSpeedRegulator();
        ~ExternalSpeedRegulator(){};

        void setSpeedLevel(double speed_level, int response_level);
    };
}