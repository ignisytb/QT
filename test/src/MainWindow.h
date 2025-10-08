#pragma once
#include <QWidget>
#include <QMouseEvent>
#include <QPoint>

class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(int w, int h, int fps, QWidget* parent = nullptr);
};
