#pragma once
#include <iostream>

namespace carm {
// such as std::optional, but with error code and message, easy implementation
template <typename T, typename E = int, E SUCCESS = 0>
struct Optional {
    constexpr static E SUCCESS_CODE = SUCCESS;

    T value;
    E code = SUCCESS;
    std::string msg;

    operator bool() const { return code == SUCCESS; }
};

template <typename U>
inline std::ostream& operator<<(std::ostream& os, const Optional<U>& result) {
    if (result.code == Optional<U>::SUCCESS_CODE)
        os << "Success: " << result.value;
    else
        os << "Error: " << to_string(result.code) << " - " << result.msg;
    return os;
}
}  // namespace carm
