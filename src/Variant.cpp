#include "Variant.h"
#include <algorithm>
#include <cmath>

float position(int x, int y, int w, int h, int direction) {
    switch (direction) {
        case 1: return float(x) / std::max(1, w);
        case 2: return float(y) / std::max(1, h);
        case 3: return float(x + y) / std::max(1, w + h);
        default:
            double radius = std::hypot(w, h) / 2;
            double distance = std::hypot(x - w / 2.0, y - h / 2.0);
            return radius == 0 ? 0.f : float(distance / radius);
    }
}

void GradientProcessor::apply(Image& image, const std::vector<Color>& colors, int direction) {
    int w = image.get_width() - 1;
    int h = image.get_height() - 1;
    int intervals = int(colors.size()) - 1;
    for (int y = 0; y <= h; ++y) {
        for (int x = 0; x <= w; ++x) {
            float t = position(x, y, w, h, direction) * intervals;
            int i = std::min(int(t), intervals - 1);
            image.at(x, y) = colors[i].lerp(colors[i + 1], t - i);
        }
    }
}

float clip(float channel) {
    return std::clamp(channel, 0.f, 1.f);
}

void ImageFilter::apply(Image& image, int filter, float contrast) {
    for (int y = 0; y < image.get_height(); ++y) {
        for (int x = 0; x < image.get_width(); ++x) {
            Color& pixel = image.at(x, y);
            float r = pixel.r, g = pixel.g, b = pixel.b;

            if (filter == 1) { // Сепия
                pixel.r = clip(0.393f * r + 0.769f * g + 0.189f * b);
                pixel.g = clip(0.349f * r + 0.686f * g + 0.168f * b);
                pixel.b = clip(0.272f * r + 0.534f * g + 0.131f * b);
            } else if (filter == 2) { // Инверсия
                pixel.r = 1 - r;
                pixel.g = 1 - g;
                pixel.b = 1 - b;
            } else if (filter == 3) { // Контраст
                pixel.r = clip(0.5f + contrast * (r - 0.5f));
                pixel.g = clip(0.5f + contrast * (g - 0.5f));
                pixel.b = clip(0.5f + contrast * (b - 0.5f));
            } else if (filter == 4) {
                pixel.r = pixel.g = pixel.b = pixel.to_grayscale() / 255.f;
            }
        }
    }
}
