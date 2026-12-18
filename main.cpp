#include "Exporter.h"
#include "Shapes.h"
#include "Variant.h"
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

string ask(const string& prompt) {
    cout << prompt << ": ";
    string line;
    if (!getline(cin, line))
        throw runtime_error("Ввод завершён");
    return line;
}

int number(const string& prompt, int low, int high) {
    istringstream input(ask(prompt));
    int value;
    char extra;
    if (!(input >> value) || input >> extra || value < low || value > high)
        throw invalid_argument("Введите целое число от " + to_string(low) + " до " + to_string(high));
    return value;
}

float coefficient(const string& prompt, float limit) {
    istringstream input(ask(prompt));
    float value;
    char extra;
    if (!(input >> value) || input >> extra || !isfinite(value) || value < 0 || value > limit)
        throw invalid_argument("Неверный коэффициент");
    return value;
}

Point readPoint(const string& prompt) {
    istringstream input(ask(prompt + " (x y)"));
    Point p;
    char extra;
    if (!(input >> p.x >> p.y) || input >> extra)
        throw invalid_argument("Введите две целые координаты");
    if (p.x < -10000 || p.x > 10000 || p.y < -10000 || p.y > 10000)
        throw invalid_argument("Координаты от -10000 до 10000");
    return p;
}

Color readColor(const string& prompt) {
    istringstream input(ask(prompt + " (R G B)"));
    int r, g, b;
    char extra;
    if (!(input >> r >> g >> b) || input >> extra)
        throw invalid_argument("Введите три целых числа");
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
        throw invalid_argument("Каналы RGB от 0 до 255");
    return Color::from_bytes(uint8_t(r), uint8_t(g), uint8_t(b));
}

void drawFigures(Canvas& canvas) {
    int choice = number("1 — прямоугольник, 2 — вложенные квадраты", 1, 2);
    if (choice == 1) {
        Rectangle rect;
        rect.center = readPoint("Центр");
        rect.width = number("Ширина фигуры", 1, 10000);
        rect.height = number("Высота фигуры", 1, 10000);
        rect.thickness = number("Толщина контура", 1, 10000);
        rect.border = readColor("Контур");
        rect.filled = number("Заливка (1 — да, 0 — нет)", 0, 1) == 1;
        if (rect.filled)
            rect.fill = readColor("Цвет заливки");
        rect.draw(canvas);
    } else {
        NestedSquares squares;
        squares.center = readPoint("Центр");
        squares.side = number("Сторона", 1, 10000);
        squares.count = number("Количество квадратов", 1, 1000);
        squares.step = number("Отступ", 1, 10000);
        squares.start = readColor("Первый цвет");
        squares.end = readColor("Последний цвет");
        squares.draw(canvas);
    }
}

void drawLine(Canvas& canvas) {
    LineSegment line;
    line.a = readPoint("Начало");
    line.b = readPoint("Конец");
    int method = number("1 — Ву, 2 — Брезенхем", 1, 2);
    line.smooth = method == 1;
    if (!line.smooth)
        line.thickness = number("Толщина", 1, 4096);
    line.color = readColor("Линия");
    line.draw(canvas);
}

void drawPolygon(Canvas& canvas, Image& image) {
    Polygon polygon;
    int count = number("Количество вершин", 3, 1000);
    for (int i = 0; i < count; ++i)
        polygon.vertices.push_back(readPoint("Вершина"));

    polygon.border = readColor("Контур");
    polygon.draw(canvas);

    Point seed = readPoint("Точка внутри многоугольника");
    Color fill = readColor("Заливка");
    float tolerance = coefficient("Допуск от 0 до 1.733", 1.733f);
    FloodFill::apply(image, seed, fill, tolerance);
}

void drawGradient(Image& image) {
    int direction = number("1 — горизонталь, 2 — вертикаль, 3 — диагональ, 4 — радиус", 1, 4);
    int count = number("Количество цветов", 2, 4096);
    vector<Color> colors;
    for (int i = 0; i < count; ++i)
        colors.push_back(readColor("Опорный цвет"));
    GradientProcessor::apply(image, colors, direction);

    int filter = number("0 — без фильтра, 1 — сепия, 2 — инверсия, 3 — контраст, 4 — серый", 0, 4);
    float contrast = 1;
    if (filter == 3)
        contrast = coefficient("Контраст от 0 до 10", 10);
    if (filter != 0)
        ImageFilter::apply(image, filter, contrast);
}

void save(const Image& image, const IPNMExporter& exporter, const string& name) {
    ofstream file(name);
    if (!file)
        throw runtime_error("Не удалось открыть файл");
    exporter.write(image, file);
    file.close();
    if (!file)
        throw runtime_error("Ошибка записи");
    cout << "Сохранено в " << name << '\n';
}

void run(int task) {
    int width = number("Ширина", 1, 4096);
    int height = number("Высота", 1, 4096);
    Image image(width, height);
    Canvas canvas(image);
    if (task != 4)
        image.clear(readColor("Фон"));

    switch (task) {
        case 1: drawFigures(canvas); break;
        case 2: drawLine(canvas); break;
        case 3: drawPolygon(canvas, image); break;
        case 4: drawGradient(image); break;
    }

    int format = number("1 — PPM, 2 — PGM", 1, 2);
    string name = ask("Имя файла без расширения");
    if (name.empty())
        throw invalid_argument("Пустое имя файла");
    if (format == 1)
        save(image, P3Exporter{}, name + ".ppm");
    else
        save(image, P2Exporter{}, name + ".pgm");
}

int main() {
    while (true) {
        cout << "\n1. Фигуры\n2. Линии\n3. Заливка\n4. Градиент\n0. Выход\n";
        try {
            int task = number("Ваш выбор", 0, 4);
            if (task == 0)
                break;
            run(task);
        } catch (const exception& error) {
            if (!cin)
                break;
            cout << "Ошибка: " << error.what() << '\n';
        }
    }
}
