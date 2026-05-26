#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "smart_ptr.h"
#include "vectorcanvas.h"

class QPushButton;
class QLineEdit;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addVector();
    void sumTriangle();
    void sumParallelogram();
    void clearVectors();
    void saveVectors();
    void loadVectors();

private:
    void createControls();

    SmartPtr<VectorCanvas> canvas;
    SmartPtr<QPushButton> addBtn, triBtn, parBtn, clearBtn, saveBtn, loadBtn;
    SmartPtr<QLineEdit> xEdit, yEdit;
    SmartPtr<QLabel> xLabel, yLabel;
};

#endif