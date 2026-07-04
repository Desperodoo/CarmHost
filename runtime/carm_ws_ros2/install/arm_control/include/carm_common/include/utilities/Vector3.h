#pragma once

#include <math.h>

namespace carm {
class Vec3 {
public:
    Vec3();
    Vec3(double a, double b, double c) : x(a), y(b), z(c) {}
    Vec3(double* arr) : x(arr[0]), y(arr[1]), z(arr[2]) {}
    ~Vec3();

    inline double& operator[](int i) {
        if (0 == i)
            return x;
        else if (1 == i)
            return y;
        else
            return z;
    }
    inline Vec3 operator*(Vec3& v2) const { return this->cross(v2); }
    inline Vec3 operator*(double ratio) const { return Vec3(x * ratio, y * ratio, z * ratio); }
    inline Vec3 cross(Vec3& v2) const {
        double a = y * v2[2] - z * v2[1];
        double b = z * v2[0] - x * v2[2];
        double c = x * v2[1] - y * v2[0];
        return Vec3(a, b, c);
    }
    inline double dot(Vec3& v2) const { return x * v2[0] + y * v2[1] + z * v2[2]; }
    inline Vec3 operator-() const { return Vec3(-x, -y, -z); }
    inline Vec3 operator-(const Vec3& v2) const { return Vec3(x - v2.x, y - v2.y, z - v2.z); }
    inline Vec3 operator+(const Vec3& v2) const {  // must be unit vector
        return Vec3(x + v2.x, y + v2.y, z + v2.z);
    }
    inline double getNorm() const { return sqrt(x * x + y * y + z * z); }
    double normalize();
    double getAngle(Vec3& v2) const;

    // private:
public:
    double norm;
    double x;
    double y;
    double z;
};
}  // namespace carm
