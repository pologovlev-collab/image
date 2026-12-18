#pragma once
#include "Image.h"

struct GradientProcessor {
    static void apply(Image& image, const std::vector<Color>& colors, int direction);
};

struct ImageFilter {
    static void apply(Image& image, int filter, float contrast);
};
