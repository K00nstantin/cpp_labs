#ifndef INTEGRATIONPLOT_H
#define INTEGRATIONPLOT_H

#include <QWidget>

enum IntegrationMethod { MethodRectangles, MethodTrapezoids, MethodSimpson };

class IntegrationPlot : public QWidget
{
    Q_OBJECT
public:
    explicit IntegrationPlot(IntegrationMethod method, QWidget *parent = nullptr);
    void setData(double a, double b, int n);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    IntegrationMethod m_method;
    double m_a, m_b;
    int m_n;
    bool m_computed;
};

#endif