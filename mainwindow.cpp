#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Векторный редактор");
    resize(900, 700);

    canvas = SmartPtr<VectorCanvas>(new VectorCanvas);
    createControls();

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(canvas.get());

    QVBoxLayout *controlLayout = new QVBoxLayout;
    controlLayout->addWidget(xLabel.get());
    controlLayout->addWidget(xEdit.get());
    controlLayout->addWidget(yLabel.get());
    controlLayout->addWidget(yEdit.get());
    controlLayout->addWidget(addBtn.get());
    controlLayout->addWidget(triBtn.get());
    controlLayout->addWidget(parBtn.get());
    controlLayout->addWidget(clearBtn.get());
    controlLayout->addWidget(saveBtn.get());
    controlLayout->addWidget(loadBtn.get());
    controlLayout->addStretch();
    mainLayout->addLayout(controlLayout);

    QWidget *central = new QWidget;
    central->setLayout(mainLayout);
    setCentralWidget(central);

    connect(addBtn.get(), &QPushButton::clicked, this, &MainWindow::addVector);
    connect(triBtn.get(), &QPushButton::clicked, this, &MainWindow::sumTriangle);
    connect(parBtn.get(), &QPushButton::clicked, this, &MainWindow::sumParallelogram);
    connect(clearBtn.get(), &QPushButton::clicked, this, &MainWindow::clearVectors);
    connect(saveBtn.get(), &QPushButton::clicked, this, &MainWindow::saveVectors);
    connect(loadBtn.get(), &QPushButton::clicked, this, &MainWindow::loadVectors);
}

MainWindow::~MainWindow() = default;

void MainWindow::createControls() {
    xLabel = SmartPtr<QLabel>(new QLabel("X:"));
    xEdit = SmartPtr<QLineEdit>(new QLineEdit("10"));
    yLabel = SmartPtr<QLabel>(new QLabel("Y:"));
    yEdit = SmartPtr<QLineEdit>(new QLineEdit("20"));
    addBtn = SmartPtr<QPushButton>(new QPushButton("Добавить вектор"));
    triBtn = SmartPtr<QPushButton>(new QPushButton("Сумма (треугольник)"));
    parBtn = SmartPtr<QPushButton>(new QPushButton("Сумма (параллелограмм)"));
    clearBtn = SmartPtr<QPushButton>(new QPushButton("Очистить всё"));
    saveBtn = SmartPtr<QPushButton>(new QPushButton("Сохранить"));
    loadBtn = SmartPtr<QPushButton>(new QPushButton("Загрузить"));
}

void MainWindow::addVector() {
    double x = xEdit->text().toDouble();
    double y = yEdit->text().toDouble();
    canvas->addVector(Vector(x, y));
}

void MainWindow::sumTriangle() {
    if (canvas->getVectors().size() < 2) {
        QMessageBox::warning(this, "Ошибка", "Добавьте хотя бы два вектора");
        return;
    }
    canvas->sumTriangle();
}

void MainWindow::sumParallelogram() {
    if (canvas->getVectors().size() < 2) {
        QMessageBox::warning(this, "Ошибка", "Добавьте хотя бы два вектора");
        return;
    }
    canvas->sumParallelogram();
}

void MainWindow::clearVectors() {
    canvas->clearVectors();
}

void MainWindow::saveVectors() {
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить векторы", "", "Text (*.txt)");
    if (!fileName.isEmpty()) {
        canvas->saveToFile(fileName);
    }
}

void MainWindow::loadVectors() {
    QString fileName = QFileDialog::getOpenFileName(this, "Загрузить векторы", "", "Text (*.txt)");
    if (!fileName.isEmpty()) {
        canvas->loadFromFile(fileName);
    }
}