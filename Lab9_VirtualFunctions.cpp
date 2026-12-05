#include <iostream>
#include <string>
#include <cmath>
#include <sstream>
#include <windows.h>

using namespace std;

const double PI = 3.14159265358979323846;

class Figure {
protected:
    double x, y;
    double angle;
    double scale;
    bool visible;

public:
    Figure(double x = 0, double y = 0, double angle = 0, double scale = 1)
        : x(x), y(y), angle(angle), scale(scale > 0 ? scale : 1), visible(false) {
    }

    virtual ~Figure() {}

    virtual void show() = 0;

    virtual void hide() {
        visible = false;
        cout << "Фігуру приховано" << endl;
    }

    void rotate(double deg) {
        angle = fmod(angle + deg, 360.0);
        if (angle < 0) angle += 360.0;
    }

    void move(double dx, double dy) {
        x += dx;
        y += dy;
    }

    void setScale(double s) {
        if (s > 0) scale = s;
    }

    bool isVisible() const { return visible; }

    virtual string toString() const {
        ostringstream os;
        os << "центр: (" << x << "; " << y << "), кут: " << angle
            << " град, масштаб: " << scale
            << ", " << (visible ? "видима" : "невидима");
        return os.str();
    }
};

class RectFigure : public Figure {
private:
    double width;
    double height;

public:
    RectFigure(double x, double y, double width, double height,
        double angle = 0, double scale = 1)
        : Figure(x, y, angle, scale),
        width(width > 0 ? width : 1),
        height(height > 0 ? height : 1) {
    }

    double area() const { return width * scale * height * scale; }
    double perimeter() const { return 2 * (width + height) * scale; }

    void show() override {
        visible = true;
        cout << "Прямокутник " << width << " x " << height << ", "
            << toString() << endl;

        double hw = width * scale / 2;
        double hh = height * scale / 2;
        double cx[4] = { -hw,  hw, hw, -hw };
        double cy[4] = { -hh, -hh, hh,  hh };
        double rad = angle * PI / 180.0;

        cout << "Вершини:" << endl;
        for (int i = 0; i < 4; i++) {
            double px = x + cx[i] * cos(rad) - cy[i] * sin(rad);
            double py = y + cx[i] * sin(rad) + cy[i] * cos(rad);
            cout << "  (" << round(px * 100) / 100 << "; "
                << round(py * 100) / 100 << ")" << endl;
        }
        cout << "Площа: " << area() << ", периметр: " << perimeter() << endl;
    }

    void hide() override {
        visible = false;
        cout << "Прямокутник " << width << " x " << height << " приховано" << endl;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    RectFigure r(0, 0, 4, 2);

    cout << "--- Показати фігуру ---" << endl;
    r.show();

    cout << endl << "--- Повернути на 90 градусів ---" << endl;
    r.rotate(90);
    r.show();

    cout << endl << "--- Пересунути на вектор (5; -3) ---" << endl;
    r.move(5, -3);
    r.show();

    cout << endl << "--- Змінити масштаб (x2) ---" << endl;
    r.setScale(2);
    r.show();

    cout << endl << "--- Зробити невидимою ---" << endl;
    r.hide();

    cout << endl << "--- Робота через вказівник на базовий клас ---" << endl;
    Figure* fig = new RectFigure(1, 1, 3, 3, 45);
    fig->show();
    fig->rotate(-45);
    fig->move(2, 2);
    fig->show();
    fig->hide();
    delete fig;

    return 0;
}