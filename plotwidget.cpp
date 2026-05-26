#include "plotwidget.h"
#include <QPainter>
#include <QtMath>
#include <cmath>

using namespace std;

double func(double x) {
    if (x <= 1.0) return 0.0;
    return pow(sin(x), 2) / (x * x * sqrt(x * x - 1));
}

double integrateRectangles(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        double x = a + h * (i + 0.5);
        sum += func(x);
    }
    return sum * h;
}

double integrateTrapezoids(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = (func(a) + func(b)) / 2.0;
    for (int i = 1; i < n; ++i) {
        double x = a + i * h;
        sum += func(x);
    }
    return sum * h;
}

double integrateSimpson(double a, double b, int n) {
    if (n % 2 != 0) n++;
    double h = (b - a) / n;
    double sum = func(a) + func(b);
    for (int i = 1; i < n; ++i) {
        double x = a + i * h;
        if (i % 2 == 0)
            sum += 2.0 * func(x);
        else
            sum += 4.0 * func(x);
    }
    return sum * h / 3.0;
}

PlotWidget::PlotWidget(QWidget *parent)
    : QWidget(parent), computed(false) {}

void PlotWidget::setData(double a, double b, bool comp) {
    this->a = a;
    this->b = b;
    computed = comp;
    update();
}

void PlotWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    if (!computed) return;

    int w = width();
    int h = height();
    if (w <= 1 || h <= 1) return;

    painter.setPen(QPen(Qt::black, 1));
    double x0 = 40, y0 = h - 30;
    painter.drawLine(20, y0, w - 20, y0);
    painter.drawLine(x0, 20, x0, h - 20);
    painter.drawLine(w - 20, y0 - 3, w - 20, y0 + 3);
    painter.drawLine(x0 - 3, 20, x0 + 3, 20);

    double minX = a, maxX = b;
    double maxY = 0;
    for (int i = 0; i < 200; ++i) {
        double x = a + (b - a) * i / 199.0;
        double y = fabs(func(x));
        if (y > maxY) maxY = y;
    }
    if (maxY < 0.01) maxY = 0.01;
    double scaleX = (w - 60) / (maxX - minX);
    double scaleY = (h - 60) / maxY;

    painter.setPen(QPen(Qt::red, 2));
    double prevX = a, prevY = func(a);
    bool first = true;
    for (int i = 1; i < 200; ++i) {
        double x = a + (b - a) * i / 199.0;
        double y = func(x);
        int px1 = x0 + (prevX - minX) * scaleX;
        int py1 = y0 - prevY * scaleY;
        int px2 = x0 + (x - minX) * scaleX;
        int py2 = y0 - y * scaleY;
        if (py1 >= 0 && py1 <= h && py2 >= 0 && py2 <= h) {
            if (first) {
                painter.drawPoint(px1, py1);
                first = false;
            }
            painter.drawLine(px1, py1, px2, py2);
        }
        prevX = x;
        prevY = y;
    }
}