#pragma once

#include <string>
using std::string;
enum BaseRequirements {
    PLAN_BASE_REQUEST_RESET = 0,
    PLAN_BASE_ON_ERROR,
    INTERPOLATOR_BASE_CMD_DONE = 10,
    INTERPOLATOR_BASE_PAUSING,
    INTERPOLATOR_BASE_PAUSE_DONE,
    INTERPOLATOR_BASE_REQUEST_RESET,
    INTERPOLATOR_BASE_ON_ERROR,

    INTERPOLATOR_BASE_TEST = 20,
};
enum BaseErrorCode { PLAN_BASE_ERROR = 0, INTERPOLATOR_BASE_ERROR = 10 };

class iBaseRequestListener {
public:
    iBaseRequestListener() {}
    virtual ~iBaseRequestListener() {}

    virtual void onBaseRequest(BaseRequirements job) {}
    // virtual void onBaseError(BaseErrorCode err, string error_msg) {}
};