#include "integratedialog.h"
#include "integrationplot.h"
#include "plotwidget.h"   
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QDoubleSpinBox>
#include <QSpinBox>

IntegrateDialog::IntegrateDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Численное интегрирование – визуализация методов");
    resize(700, 550);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QFormLayout *form = new QFormLayout();
    aEdit = new QDoubleSpinBox();
    aEdit->setRange(1.01, 1000);
    aEdit->setValue(2.0);
    bEdit = new QDoubleSpinBox();
    bEdit->setRange(1.01, 1000);
    bEdit->setValue(5.0);
    nEdit = new QSpinBox();
    nEdit->setRange(2, 200);
    nEdit->setValue(10);
    form->addRow("Нижний предел a (>1):", aEdit);
    form->addRow("Верхний предел b:", bEdit);
    form->addRow("Количество разбиений (n):", nEdit);

    calcBtn = new QPushButton("Вычислить и обновить графики");
    connect(calcBtn, &QPushButton::clicked, this, &IntegrateDialog::calculate);

    resultLabel = new QLabel();
    resultLabel->setWordWrap(true);
    resultLabel->setFrameStyle(QFrame::Panel | QFrame::Sunken);

    tabWidget = new QTabWidget();
    plotRect = new IntegrationPlot(MethodRectangles);
    plotTrap = new IntegrationPlot(MethodTrapezoids);
    plotSimp = new IntegrationPlot(MethodSimpson);
    tabWidget->addTab(plotRect, "Прямоугольники");
    tabWidget->addTab(plotTrap, "Трапеции");
    tabWidget->addTab(plotSimp, "Параболы (Симпсон)");

    mainLayout->addLayout(form);
    mainLayout->addWidget(calcBtn);
    mainLayout->addWidget(resultLabel);
    mainLayout->addWidget(tabWidget, 1);

    QPushButton *closeBtn = new QPushButton("Закрыть");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    mainLayout->addWidget(closeBtn);
}

void IntegrateDialog::calculate()
{
    double a = aEdit->value();
    double b = bEdit->value();
    int n = nEdit->value();
    if (a <= 1.0 || b <= a || n <= 0) {
        QMessageBox::warning(this, "Ошибка", "Параметры неверны: a>1, b>a, n>0");
        return;
    }
    double rect = integrateRectangles(a, b, n);
    double trap = integrateTrapezoids(a, b, n);
    double simp = integrateSimpson(a, b, n);
    QString text = QString("Прямоугольники: %1\nТрапеции: %2\nПараболы: %3")
                       .arg(rect, 0, 'g', 6)
                       .arg(trap, 0, 'g', 6)
                       .arg(simp, 0, 'g', 6);
    resultLabel->setText(text);

    plotRect->setData(a, b, n);
    plotTrap->setData(a, b, n);
    plotSimp->setData(a, b, n);
}