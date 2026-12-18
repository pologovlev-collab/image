#pragma once
#include "Color.h"
#include <vector>
class Image {
private:
    std::size_t index(int x, int y) const;
    int width;
    int height;
    std::vector<Color> pixels;

public:
    Color *data() { return pixels.data(); }
    const Color *data() const { return pixels.data(); }
    Image(int w, int h);
    int get_width() const;
    int get_height() const;
    Color &at(int x, int y);
    const Color &at(int x, int y) const;
    void clear(const Color &color);
    void resize(int w, int h);
};