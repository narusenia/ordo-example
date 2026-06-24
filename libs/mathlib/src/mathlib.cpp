#include "mathlib/mathlib.h"
#include <cmath>
#include <cstdio>

namespace mathlib {

double lerp(double a, double b, double t) {
    return a + (b - a) * t;
}

double clamp(double value, double min, double max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

double deg_to_rad(double degrees) {
    return degrees * M_PI / 180.0;
}

double rad_to_deg(double radians) {
    return radians * 180.0 / M_PI;
}

Vec2 Vec2::operator+(const Vec2& other) const {
    return {x + other.x, y + other.y};
}

Vec2 Vec2::operator-(const Vec2& other) const {
    return {x - other.x, y - other.y};
}

Vec2 Vec2::operator*(double scalar) const {
    return {x * scalar, y * scalar};
}

double Vec2::dot(const Vec2& other) const {
    return x * other.x + y * other.y;
}

double Vec2::length() const {
    return std::sqrt(x * x + y * y);
}

Vec2 Vec2::normalized() const {
    double len = length();
    if (len == 0.0) return {0.0, 0.0};
    return {x / len, y / len};
}

#ifdef MATHLIB_SIMD
void simd_add(const float* a, const float* b, float* out, int n) {
    for (int i = 0; i < n; ++i) {
        out[i] = a[i] + b[i];
    }
}
#endif

void log_debug([[maybe_unused]] const char* msg) {
#ifdef MATHLIB_LOGGING
    std::fprintf(stderr, "[mathlib] %s\n", msg);
#endif
}

} // namespace mathlib
