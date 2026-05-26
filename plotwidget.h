#ifndef PLOTWIDGET_H
#define PLOTWIDGET_H

#include <QWidget>

double func(double x);
double integrateRectangles(double a, double b, int n);
double integrateTrapezoids(double a, double b, int n);
double integrateSimpson(double a, double b, int n);

class PlotWidget : public QWidget {
    Q_OBJECT
public:
    PlotWidget(QWidget *parent = nullptr);
    void setData(double a, double b, bool comp);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double a, b;
    bool computed;
};

#endif