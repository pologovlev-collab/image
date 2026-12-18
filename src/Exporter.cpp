#include "Exporter.h"
#include <algorithm>
#include <cmath>

int channel(float value) {
    return int(std::round(std::clamp(value, 0.f, 1.f) * 255));
}

void P3Exporter::write(const Image& image, std::ostream& out) const {
    out << "P3\n" << image.get_width() << ' ' << image.get_height() << "\n255\n";
    for (int y = 0; y < image.get_height(); ++y) {
        for (int x = 0; x < image.get_width(); ++x) {
            Color c = image.at(x, y);
            out << channel(c.r) << ' ' << channel(c.g) << ' ' << channel(c.b) << '\n';
        }
    }
}

void P2Exporter::write(const Image& image, std::ostream& out) const {
    out << "P2\n" << image.get_width() << ' ' << image.get_height() << "\n255\n";
    for (int y = 0; y < image.get_height(); ++y) {
        for (int x = 0; x < image.get_width(); ++x) {
            out << int(image.at(x, y).to_grayscale()) << '\n';
        }
    }
}
