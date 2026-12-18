#pragma once
#include "Image.h"

struct Point {
    int x = 0, y = 0;
};

class Canvas {
    Image& image;
    Color pen;

public:
    explicit Canvas(Image& img) : image(img) {}
    void set_pen(Color color) { pen = color; }
    void plot(int x, int y, float coverage = 1);
    int width() const { return image.get_width(); }
    int height() const { return image.get_height(); }
};

struct IShape {
    virtual ~IShape() = default;
    virtual void draw(Canvas& canvas) const = 0;
};

struct Rectangle : IShape {
    Point center;
    int width = 1, height = 1, thickness = 1;
    Color border, fill;
    bool filled = false;

    void draw(Canvas& canvas) const override;
};

struct NestedSquares : IShape {
    Point center;
    int side = 1, count = 1, step = 1;
    Color start, end;

    void draw(Canvas& canvas) const override;
};

struct LineSegment : IShape {
    Point a, b;
    Color color;
    int thickness = 1;
    bool smooth = false;

    void draw(Canvas& canvas) const override;
};

struct Polygon : IShape {
    std::vector<Point> vertices;
    Color border;

    void draw(Canvas& canvas) const override;
};

struct FloodFill {
    static void apply(Image& image, Point seed, Color color, float tolerance);
};
