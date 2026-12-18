#include "Color.h"
#include <algorithm>
#include <cmath>

Color Color::from_bytes(uint8_t R, uint8_t G, uint8_t B, uint8_t A) {
    return {R / 255.f, G / 255.f, B / 255.f, A / 255.f};
}

uint8_t Color::to_grayscale() const {
    float y = 0.299f * r + 0.587f * g + 0.114f * b;
    return static_cast<uint8_t>(std::round(std::clamp(y, 0.f, 1.f) * 255));
}

Color Color::operator*(float k) const {
    return {r * k, g * k, b * k, a * k};
}

Color Color::operator+(const Color& other) const {
    return {r + other.r, g + other.g, b + other.b, a + other.a};
}

Color Color::lerp(const Color& target, float t) const {
    t = std::clamp(t, 0.f, 1.f);
    return (*this) * (1 - t) + target * t;
}

Color Color::blend(const Color& src) const {
    float background = a * (1 - src.a);
    float alpha = src.a + background;
    if (alpha == 0)
        return {0, 0, 0, 0};

    return {
        (src.r * src.a + r * background) / alpha,
        (src.g * src.a + g * background) / alpha,
        (src.b * src.a + b * background) / alpha,
        alpha
    };
}
