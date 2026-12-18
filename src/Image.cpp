#include "Image.h"
#include <algorithm>
#include <stdexcept>

Image::Image(int w, int h) {
    resize(w, h);
}

int Image::get_width() const { return width; }
int Image::get_height() const { return height; }

void Image::resize(int w, int h) {
    if (w < 1 || h < 1 || w > 4096 || h > 4096)
        throw std::invalid_argument("Размер холста должен быть от 1 до 4096");

    std::vector<Color> buffer(w * h);
    pixels.swap(buffer);
    width = w;
    height = h;
}

void Image::clear(const Color& color) {
    std::fill(pixels.begin(), pixels.end(), color);
}

std::size_t Image::index(int x, int y) const {
    if (x < 0 || y < 0 || x >= width || y >= height)
        throw std::out_of_range("Пиксель за границами холста");
    return y * width + x;
}

Color& Image::at(int x, int y) {
    return pixels[index(x, y)];
}

const Color& Image::at(int x, int y) const {
    return pixels[index(x, y)];
}
