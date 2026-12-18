#pragma once
#include <cstdint>
struct Color {
    float r = 0;
    float g = 0;
    float b = 0;
    float a = 1;
    Color operator*(float k) const;
    Color operator+(const Color &c) const;
    uint8_t to_grayscale() const;
    Color lerp(const Color &target, float t) const;
    Color blend(const Color &src) const;
    static Color from_bytes(uint8_t R, uint8_t G, uint8_t B, uint8_t A = 255);
};
