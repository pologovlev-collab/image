#include "Shapes.h"
#include <algorithm>
#include <queue>

void Canvas::plot(int x, int y, float coverage) {
    if (x < 0 || y < 0 || x >= width() || y >= height())
        return;

    Color ink = pen;
    ink.a *= coverage;
    Color& pixel = image.at(x, y);
    pixel = pixel.blend(ink);
}

void Rectangle::draw(Canvas& canvas) const {
    int left = center.x - width / 2;
    int top = center.y - height / 2;
    int right = left + width;
    int bottom = top + height;

    for (int y = std::max(0, top); y < std::min(bottom, canvas.height()); ++y) {
        for (int x = std::max(0, left); x < std::min(right, canvas.width()); ++x) {
            bool edge = x < left + thickness || x >= right - thickness ||
                        y < top + thickness || y >= bottom - thickness;
            if (edge || filled) {
                canvas.set_pen(edge ? border : fill);
                canvas.plot(x, y);
            }
        }
    }
}

void NestedSquares::draw(Canvas& canvas) const {
    Rectangle square;
    square.center = center;

    for (int i = 0; i < count; ++i) {
        int size = side - 2 * i * step;
        if (size <= 0)
            break;

        float t = count == 1 ? 0.f : float(i) / (count - 1);
        square.width = size;
        square.height = size;
        square.border = start.lerp(end, t);
        square.draw(canvas);
    }
}

void Polygon::draw(Canvas& canvas) const {
    LineSegment edge;
    edge.color = border;
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        edge.a = vertices[i];
        edge.b = vertices[(i + 1) % vertices.size()];
        edge.draw(canvas);
    }
}

void FloodFill::apply(Image& image, Point seed, Color color, float tolerance) {
    Color original = image.at(seed.x, seed.y);
    int w = image.get_width();
    int h = image.get_height();
    std::vector<bool> visited(w * h);
    std::queue<Point> points;
    points.push(seed);

    while (!points.empty()) {
        Point p = points.front();
        points.pop();
        int x = p.x;
        int y = p.y;
        if (x < 0 || y < 0 || x >= w || y >= h)
            continue;
        if (visited[y * w + x])
            continue;
        visited[y * w + x] = true;

        Color& pixel = image.at(x, y);
        float dr = pixel.r - original.r;
        float dg = pixel.g - original.g;
        float db = pixel.b - original.b;
        if (dr * dr + dg * dg + db * db > tolerance * tolerance)
            continue;

        pixel = color;
        points.push({x - 1, y});
        points.push({x + 1, y});
        points.push({x, y - 1});
        points.push({x, y + 1});
    }
}
