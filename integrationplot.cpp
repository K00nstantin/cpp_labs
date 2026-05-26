#include "integrationplot.h"
#include "plotwidget.h"   
#include <QPainter>
#include <QPainterPath>  
#include <QtMath>
#include <cmath>

IntegrationPlot::IntegrationPlot(IntegrationMethod method, QWidget *parent)
    : QWidget(parent), m_method(method), m_computed(false)
{
    setMinimumSize(400, 300);
}

void IntegrationPlot::setData(double a, double b, int n)
{
    m_a = a; m_b = b; m_n = n; m_computed = true;
    update();
}

void IntegrationPlot::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    if (!m_computed) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    int w = width();
    int h = height();
    if (w <= 1 || h <= 1) return;

    painter.setPen(QPen(Qt::black, 1));
    double x0 = 40, y0 = h - 30;
    painter.drawLine(20, y0, w - 20, y0);
    painter.drawLine(x0, 20, x0, h - 20);
    painter.drawLine(w - 20, y0 - 3, w - 20, y0 + 3);
    painter.drawLine(x0 - 3, 20, x0 + 3, 20);

    double minX = m_a, maxX = m_b;
    double maxY = 0;
    for (int i = 0; i < 200; ++i) {
        double x = m_a + (m_b - m_a) * i / 199.0;
        double y = fabs(func(x));
        if (y > maxY) maxY = y;
    }
    if (maxY < 0.01) maxY = 0.01;
    double scaleX = (w - 60) / (maxX - minX);
    double scaleY = (h - 60) / maxY;

    painter.setPen(QPen(Qt::red, 2));
    double prevX = m_a, prevY = func(m_a);
    for (int i = 1; i < 200; ++i) {
        double x = m_a + (m_b - m_a) * i / 199.0;
        double y = func(x);
        int px1 = x0 + (prevX - minX) * scaleX;
        int py1 = y0 - prevY * scaleY;
        int px2 = x0 + (x - minX) * scaleX;
        int py2 = y0 - y * scaleY;
        if (py1 >= 0 && py1 <= h && py2 >= 0 && py2 <= h) {
            painter.drawLine(px1, py1, px2, py2);
        }
        prevX = x; prevY = y;
    }

    painter.setPen(QPen(Qt::blue, 1));
    painter.setBrush(QBrush(QColor(0, 0, 255, 80)));
    double h_step = (m_b - m_a) / m_n;

    if (m_method == MethodRectangles) {
        for (int i = 0; i < m_n; ++i) {
            double x = m_a + h_step * (i + 0.5);
            double y = func(x);
            int x_left = x0 + (m_a + i * h_step - minX) * scaleX;
            int x_right = x0 + (m_a + (i+1) * h_step - minX) * scaleX;
            int y_top = y0 - y * scaleY;
            int y_bottom = y0;
            painter.drawRect(x_left, y_top, x_right - x_left, y_bottom - y_top);
        }
    }
    else if (m_method == MethodTrapezoids) {
        for (int i = 0; i < m_n; ++i) {
            double x1 = m_a + i * h_step;
            double x2 = m_a + (i+1) * h_step;
            double y1 = func(x1);
            double y2 = func(x2);
            int px1 = x0 + (x1 - minX) * scaleX;
            int px2 = x0 + (x2 - minX) * scaleX;
            int py1 = y0 - y1 * scaleY;
            int py2 = y0 - y2 * scaleY;
            QPolygonF poly;
            poly << QPointF(px1, py1) << QPointF(px2, py2) << QPointF(px2, y0) << QPointF(px1, y0);
            painter.drawPolygon(poly);
        }
    }
    else if (m_method == MethodSimpson) {
        if (m_n % 2 != 0) return;
        painter.setPen(QPen(Qt::darkGreen, 1));
        painter.setBrush(QBrush(QColor(0, 128, 0, 60)));
        for (int i = 0; i < m_n; i += 2) {
            double x0p = m_a + i * h_step;
            double x1p = m_a + (i+1) * h_step;
            double x2p = m_a + (i+2) * h_step;
            double y0p = func(x0p);
            double y1p = func(x1p);
            double y2p = func(x2p);
            QPainterPath path;
            bool first = true;
            for (int k = 0; k <= 20; ++k) {
                double t = k / 20.0;
                double x = (1-t)*(1-t)*x0p + 2*(1-t)*t*x1p + t*t*x2p;
                double y = (1-t)*(1-t)*y0p + 2*(1-t)*t*y1p + t*t*y2p;
                int px = x0 + (x - minX) * scaleX;
                int py = y0 - y * scaleY;
                if (first) {
                    path.moveTo(px, py);
                    first = false;
                } else {
                    path.lineTo(px, py);
                }
            }
            int px_left = x0 + (x0p - minX) * scaleX;
            int px_right = x0 + (x2p - minX) * scaleX;
            path.lineTo(px_right, y0);
            path.lineTo(px_left, y0);
            path.closeSubpath();
            painter.drawPath(path);
        }
    }
}