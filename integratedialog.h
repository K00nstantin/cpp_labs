#ifndef INTEGRATEDIALOG_H
#define INTEGRATEDIALOG_H

#include <QDialog>
#include <QTabWidget>

class IntegrationPlot;
class QDoubleSpinBox;
class QSpinBox;
class QLabel;
class QPushButton;

class IntegrateDialog : public QDialog
{
    Q_OBJECT
public:
    explicit IntegrateDialog(QWidget *parent = nullptr);

private slots:
    void calculate();

private:
    QDoubleSpinBox *aEdit, *bEdit;
    QSpinBox *nEdit;
    QLabel *resultLabel;
    QTabWidget *tabWidget;
    IntegrationPlot *plotRect, *plotTrap, *plotSimp;
    QPushButton *calcBtn;
};

#endif