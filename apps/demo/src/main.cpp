#include <cstdio>
#include "mathlib/mathlib.h"

#ifdef DEMO_COLOR
constexpr const char* GREEN = "\033[32m";
constexpr const char* CYAN  = "\033[36m";
constexpr const char* RESET = "\033[0m";
#else
constexpr const char* GREEN = "";
constexpr const char* CYAN  = "";
constexpr const char* RESET = "";
#endif

void print_header(const char* title) {
    std::printf("\n%s=== %s ===%s\n", CYAN, title, RESET);
}

void demo_math() {
    print_header("Math Functions");

    std::printf("  lerp(0, 10, 0.3)   = %.1f\n", mathlib::lerp(0, 10, 0.3));
    std::printf("  clamp(15, 0, 10)   = %.1f\n", mathlib::clamp(15, 0, 10));
    std::printf("  deg_to_rad(180)    = %.4f\n", mathlib::deg_to_rad(180));
    std::printf("  rad_to_deg(3.14)   = %.2f\n", mathlib::rad_to_deg(3.14));
}

void demo_vec2() {
    print_header("Vec2 Operations");

    mathlib::Vec2 a{3.0, 4.0};
    mathlib::Vec2 b{1.0, 2.0};

    auto sum = a + b;
    auto diff = a - b;
    auto scaled = a * 2.0;
    auto norm = a.normalized();

    std::printf("  a = (%.1f, %.1f)\n", a.x, a.y);
    std::printf("  b = (%.1f, %.1f)\n", b.x, b.y);
    std::printf("  a + b      = (%.1f, %.1f)\n", sum.x, sum.y);
    std::printf("  a - b      = (%.1f, %.1f)\n", diff.x, diff.y);
    std::printf("  a * 2      = (%.1f, %.1f)\n", scaled.x, scaled.y);
    std::printf("  a.dot(b)   = %.1f\n", a.dot(b));
    std::printf("  a.length() = %.2f\n", a.length());
    std::printf("  a.norm()   = (%.3f, %.3f)\n", norm.x, norm.y);
}

void demo_features() {
    print_header("Feature Flags");

#ifdef DEMO_COLOR
    std::printf("  %s[active]%s color output\n", GREEN, RESET);
#else
    std::printf("  [off] color output\n");
#endif

#ifdef DEMO_VERBOSE
    std::printf("  %s[active]%s verbose mode\n", GREEN, RESET);
#else
    std::printf("  [off] verbose mode\n");
#endif

#ifdef MATHLIB_LOGGING
    std::printf("  %s[active]%s mathlib logging\n", GREEN, RESET);
    mathlib::log_debug("hello from demo!");
#else
    std::printf("  [off] mathlib logging\n");
#endif

#ifdef MATHLIB_SIMD
    std::printf("  %s[active]%s SIMD support\n", GREEN, RESET);
#else
    std::printf("  [off] SIMD support\n");
#endif
}

int main() {
    std::printf("%sOrdo Example Project%s\n", GREEN, RESET);
    std::printf("Demonstrating workspace, features, profiles, and dependencies.\n");

    demo_math();
    demo_vec2();
    demo_features();

    std::printf("\n");
    return 0;
}
