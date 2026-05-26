#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void showStudentList();
    void addStudent();
    void saveToFile();
    void loadFromFile();
    void sortByGrade();
    void sortByNameAsc();
    void sortByNameDesc();
    void openIntegrateDialog();

private:
    void refreshTable();

    QPushButton *btnFile, *btnHelp, *btnQuit, *btnAdd;
    QLineEdit *editName, *editAge, *editGroup, *editGrade;
    QTableWidget *table;
    QWidget *studentContainer;
};

#endif