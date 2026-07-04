#pragma once
#include <sys/param.h>

#include <Eigen/Core>
#include <Eigen/Geometry>
#include <Eigen/StdVector>
#include <functional>
#include <map>
#include <string>
#include <vector>

// #define MIN(a, b) (((a) < (b)) ? (a) : (b))
// #define MAX(a, b) (((a) > (b)) ? (a) : (b))
namespace carm{
    #define DOUBLE_MAX 1e10
    #define DOUBLE_MIN (-1e10)

    const double PI = 3.1415926535897932384626433832795;
    const double PI2 = 6.283185307179586231995926937088;
    const double HALF_PI = 1.57079632679489661923132169163975;
    const double GRAVITY = 9.80665;
    const double TINY = 1e-7;


    #define rad2deg(r) ((r) *180 / M_PI)
    #define deg2rad(d) ((d) *M_PI / 180)
}