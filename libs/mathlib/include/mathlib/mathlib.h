#pragma once

namespace mathlib {

double lerp(double a, double b, double t);
double clamp(double value, double min, double max);
double deg_to_rad(double degrees);
double rad_to_deg(double radians);

struct Vec2 {
    double x, y;

    Vec2 operator+(const Vec2& other) const;
    Vec2 operator-(const Vec2& other) const;
    Vec2 operator*(double scalar) const;
    double dot(const Vec2& other) const;
    double length() const;
    Vec2 normalized() const;
};

#ifdef MATHLIB_SIMD
void simd_add(const float* a, const float* b, float* out, int n);
#endif

void log_debug(const char* msg);

} // namespace mathlib
