#pragma once

#include <memory>
#include <string>
#include "cross_platform_def.h"
namespace carm{
class CARM_API iRecieveListener {
public:
    virtual ~iRecieveListener(){}

    virtual void onReceive ( const std::string &recv_msg ) = 0;
};
}
