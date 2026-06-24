#include "mathlib/mathlib.h"
#include <cassert>
#include <cmath>
#include <cstdio>

void test_lerp() {
    assert(mathlib::lerp(0, 10, 0.0) == 0.0);
    assert(mathlib::lerp(0, 10, 1.0) == 10.0);
    assert(mathlib::lerp(0, 10, 0.5) == 5.0);
    std::printf("  [PASS] lerp\n");
}

void test_clamp() {
    assert(mathlib::clamp(5, 0, 10) == 5.0);
    assert(mathlib::clamp(-1, 0, 10) == 0.0);
    assert(mathlib::clamp(15, 0, 10) == 10.0);
    std::printf("  [PASS] clamp\n");
}

void test_vec2() {
    mathlib::Vec2 a{3.0, 4.0};
    assert(std::abs(a.length() - 5.0) < 1e-9);

    auto n = a.normalized();
    assert(std::abs(n.length() - 1.0) < 1e-9);

    mathlib::Vec2 b{1.0, 0.0};
    assert(a.dot(b) == 3.0);
    std::printf("  [PASS] Vec2\n");
}

int main() {
    std::printf("mathlib tests:\n");
    test_lerp();
    test_clamp();
    test_vec2();
    std::printf("All tests passed.\n");
    return 0;
}
