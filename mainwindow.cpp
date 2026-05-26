#include "mainwindow.h"
#include "student.h"
#include "integratedialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenu>
#include <QStatusBar>
#include <QHeaderView>
#include <fstream>
#include <algorithm>

using namespace std;

extern vector<Student> students; 

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Лабораторная работа - Студенты и интегрирование");
    resize(800, 400);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(5, 5, 5, 5);  
    mainLayout->setSpacing(10);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setContentsMargins(0, 0, 0, 0);
    btnFile = new QPushButton("Файл");
    btnHelp = new QPushButton("Справка");
    btnQuit = new QPushButton("Выход");

    btnLayout->addWidget(btnFile);
    btnLayout->addWidget(btnHelp);
    btnLayout->addWidget(btnQuit);
    btnLayout->addStretch();

    studentContainer = new QWidget();
    QVBoxLayout *studentLayout = new QVBoxLayout(studentContainer);
    studentLayout->setContentsMargins(0, 0, 0, 0);

    table = new QTableWidget();
    table->setColumnCount(4);
    QStringList headers = {"ФИО", "Возраст", "Группа", "Оценка"};
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);

    QHBoxLayout *addLayout = new QHBoxLayout();
    QLabel *lName = new QLabel("ФИО:");
    editName = new QLineEdit();
    QLabel *lAge = new QLabel("Возраст:");
    editAge = new QLineEdit();
    QLabel *lGroup = new QLabel("Группа:");
    editGroup = new QLineEdit();
    QLabel *lGrade = new QLabel("Оценка:");
    editGrade = new QLineEdit();
    btnAdd = new QPushButton("Добавить");

    addLayout->addWidget(lName);
    addLayout->addWidget(editName);
    addLayout->addWidget(lAge);
    addLayout->addWidget(editAge);
    addLayout->addWidget(lGroup);
    addLayout->addWidget(editGroup);
    addLayout->addWidget(lGrade);
    addLayout->addWidget(editGrade);
    addLayout->addWidget(btnAdd);

    studentLayout->addWidget(table);
    studentLayout->addLayout(addLayout);

    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(studentContainer);
    mainLayout->addStretch(); 

    studentContainer->setVisible(false);
    QMenu *fileMenu = new QMenu(this);
    QAction *actList = fileMenu->addAction("Список студентов");
    QAction *actSave = fileMenu->addAction("Сохранить");
    QAction *actLoad = fileMenu->addAction("Открыть");

    QMenu *sortMenu = fileMenu->addMenu("Сортировки");
    QAction *actSortGrade = sortMenu->addAction("По оценке (убывание)");
    QAction *actSortNameAsc = sortMenu->addAction("По фамилии (А→Я)");
    QAction *actSortNameDesc = sortMenu->addAction("По фамилии (Я→А)");

    btnFile->setMenu(fileMenu);

    connect(actList, &QAction::triggered, this, &MainWindow::showStudentList);
    connect(actSave, &QAction::triggered, this, &MainWindow::saveToFile);
    connect(actLoad, &QAction::triggered, this, &MainWindow::loadFromFile);
    connect(actSortGrade, &QAction::triggered, this, &MainWindow::sortByGrade);
    connect(actSortNameAsc, &QAction::triggered, this, &MainWindow::sortByNameAsc);
    connect(actSortNameDesc, &QAction::triggered, this, &MainWindow::sortByNameDesc);
    connect(btnHelp, &QPushButton::clicked, this, &MainWindow::openIntegrateDialog);
    connect(btnQuit, &QPushButton::clicked, this, &MainWindow::close);
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addStudent);

    students.clear();  

}

void MainWindow::showStudentList()
{
    studentContainer->setVisible(true);
    refreshTable();
    statusBar()->showMessage("Список студентов загружен", 1500);
}

void MainWindow::refreshTable()
{
    table->setRowCount((int)students.size());
    for (size_t i = 0; i < students.size(); ++i) {
        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(students[i].fullName)));
        table->setItem(i, 1, new QTableWidgetItem(QString::number(students[i].age)));
        table->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(students[i].group)));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(students[i].grade)));
    }
}

void MainWindow::addStudent()
{
    QString name = editName->text().trimmed();
    QString group = editGroup->text().trimmed();
    int age = editAge->text().toInt();
    int grade = editGrade->text().toInt();
    if (name.isEmpty() || group.isEmpty() || age <= 0 || grade < 0 || grade > 100) {
        QMessageBox::warning(this, "Ошибка", "Некорректные данные студента");
        return;
    }
    students.push_back({name.toStdString(), age, group.toStdString(), grade});
    refreshTable();
    editName->clear();
    editGroup->clear();
    editAge->clear();
    editGrade->clear();
}

void MainWindow::saveToFile()
{
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить файл", "", "Text files (*.txt);;All files (*)");
    if (filename.isEmpty()) return;
    if (!filename.endsWith(".txt", Qt::CaseInsensitive))
        filename += ".txt";
    ofstream out(filename.toStdString());
    if (!out) {
        QMessageBox::critical(this, "Ошибка", "Не удалось создать файл");
        return;
    }
    for (const auto &s : students) {
        out << s.fullName << "|" << s.age << "|" << s.group << "|" << s.grade << "\n";
    }
    out.close();
    statusBar()->showMessage("Сохранено в " + filename, 2000);
}

void MainWindow::loadFromFile()
{
    QString filename = QFileDialog::getOpenFileName(this, "Открыть файл", "", "Text files (*.txt);;All files (*)");
    if (filename.isEmpty()) return;
    ifstream in(filename.toStdString());
    if (!in) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл");
        return;
    }
    students.clear();
    string line;
    int lineNum = 0;
    int loadedCount = 0;
    while (getline(in, line)) {
        lineNum++;
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1+1);
        size_t p3 = line.find('|', p2+1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) {
            statusBar()->showMessage(QString("Ошибка в строке %1: неверный формат").arg(lineNum), 3000);
            continue;
        }
        Student s;
        s.fullName = line.substr(0, p1);
        s.fullName.erase(0, s.fullName.find_first_not_of(" \t"));
        s.fullName.erase(s.fullName.find_last_not_of(" \t") + 1);
        try {
            s.age = stoi(line.substr(p1+1, p2-p1-1));
            s.group = line.substr(p2+1, p3-p2-1);
            s.group.erase(0, s.group.find_first_not_of(" \t"));
            s.group.erase(s.group.find_last_not_of(" \t") + 1);
            s.grade = stoi(line.substr(p3+1));
        } catch (...) {
            statusBar()->showMessage(QString("Ошибка преобразования чисел в строке %1").arg(lineNum), 3000);
            continue;
        }
        students.push_back(s);
        loadedCount++;
    }
    in.close();
    if (loadedCount > 0) {
        statusBar()->showMessage(QString("Загружено %1 записей из %2").arg(loadedCount).arg(filename), 3000);
    } else {
        statusBar()->showMessage("Не удалось загрузить ни одной записи (проверьте формат файла)", 3000);
    }
    if (studentContainer->isVisible()) {
        refreshTable();
    }
}

void MainWindow::sortByGrade()
{
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) { return a.grade > b.grade; });
    if (studentContainer->isVisible()) refreshTable();
    statusBar()->showMessage("Отсортировано по оценке", 1000);
}

void MainWindow::sortByNameAsc()
{
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) { return a.fullName < b.fullName; });
    if (studentContainer->isVisible()) refreshTable();
    statusBar()->showMessage("Отсортировано по фамилии (А→Я)", 1000);
}

void MainWindow::sortByNameDesc()
{
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) { return a.fullName > b.fullName; });
    if (studentContainer->isVisible()) refreshTable();
    statusBar()->showMessage("Отсортировано по фамилии (Я→А)", 1000);
}

void MainWindow::openIntegrateDialog()
{
    IntegrateDialog dlg(this);
    dlg.exec();
}