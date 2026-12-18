#include "Shapes.h"
#include <algorithm>
#include <cmath>

// Брезенхем для любого направления. Возвращаем все точки, включая концы.
std::vector<Point> bresenham(Point a, Point b) {
    std::vector<Point> points;
    int dx = std::abs(b.x - a.x);
    int dy = std::abs(b.y - a.y);
    int stepX = a.x < b.x ? 1 : -1;
    int stepY = a.y < b.y ? 1 : -1;
    int error = dx - dy;

    while (true) {
        points.push_back(a);
        if (a.x == b.x && a.y == b.y)
            break;

        int twice = 2 * error;
        if (twice > -dy) {
            error -= dy;
            a.x += stepX;
        }
        if (twice < dx) {
            error += dx;
            a.y += stepY;
        }
    }
    return points;
}

Point shifted(Point p, double nx, double ny, int distance) {
    p.x += int(std::round(nx * distance));
    p.y += int(std::round(ny * distance));
    return p;
}

void thickLine(Canvas& canvas, Point a, Point b, int thickness) {
    if (a.x > b.x || (a.x == b.x && a.y > b.y))
        std::swap(a, b);

    // Единичная нормаль к отрезку.
    int dx = b.x - a.x;
    int dy = b.y - a.y;
    double length = std::hypot(dx, dy);
    double nx = -dy / length;
    double ny = dx / length;

    // Центральный пиксель тоже входит в толщину.
    int low = -thickness / 2;
    int high = low + thickness - 1;
    Point corners[] = {
        shifted(a, nx, ny, low),  shifted(b, nx, ny, low),
        shifted(b, nx, ny, high), shifted(a, nx, ny, high)
    };

    // Для каждой строки находим крайние точки четырёх сторон.
    std::vector<int> left(canvas.height(), canvas.width());
    std::vector<int> right(canvas.height(), -1);
    // Пятая линия — ось отрезка. Она сохраняет концы при округлении углов.
    for (int i = 0; i < 5; ++i) {
        Point start = i == 4 ? a : corners[i];
        Point end = i == 4 ? b : corners[(i + 1) % 4];
        for (Point p : bresenham(start, end)) {
            if (p.y < 0 || p.y >= canvas.height())
                continue;
            left[p.y] = std::min(left[p.y], p.x);
            right[p.y] = std::max(right[p.y], p.x);
        }
    }

    for (int y = 0; y < canvas.height(); ++y) {
        int first = std::max(0, left[y]);
        int last = std::min(canvas.width() - 1, right[y]);
        for (int x = first; x <= last; ++x)
            canvas.plot(x, y);
    }
}

void wu(Canvas& canvas, Point a, Point b) {
    bool steep = std::abs(b.y - a.y) > std::abs(b.x - a.x);
    if (steep) {
        std::swap(a.x, a.y);
        std::swap(b.x, b.y);
    }
    if (a.x > b.x)
        std::swap(a, b);

    double slope = double(b.y - a.y) / (b.x - a.x);
    for (int x = a.x; x <= b.x; ++x) {
        double y = a.y + slope * (x - a.x);
        int row = int(std::floor(y));
        float fraction = float(y - row);
        float weight = (x == a.x || x == b.x) ? 0.5f : 1.f;
        if (steep) {
            canvas.plot(row, x, (1 - fraction) * weight);
            canvas.plot(row + 1, x, fraction * weight);
        } else {
            canvas.plot(x, row, (1 - fraction) * weight);
            canvas.plot(x, row + 1, fraction * weight);
        }
    }
}

void LineSegment::draw(Canvas& canvas) const {
    canvas.set_pen(color);
    if (a.x == b.x && a.y == b.y) {
        Rectangle dot;
        dot.center = a;
        dot.width = dot.height = dot.thickness = smooth ? 1 : thickness;
        dot.border = color;
        dot.draw(canvas);
    } else if (smooth) {
        wu(canvas, a, b);
    } else if (thickness == 1) {
        for (Point p : bresenham(a, b))
            canvas.plot(p.x, p.y);
    } else {
        thickLine(canvas, a, b, thickness);
    }
}
