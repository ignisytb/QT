#pragma once
#include <QWidget>

class MainWindow : public QWidget {
	Q_OBJECT
public:
	explicit MainWindow(int W, int H, int fps, QWidget* parent = nullptr);
};