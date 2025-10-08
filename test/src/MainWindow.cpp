#include "MainWindow.h"
#include "Canvas.h"
#include <QLabel>
#include <QVBoxLayout>

MainWindow::MainWindow(int w, int h, int fps, QWidget* parent) : QWidget(parent){
    setWindowTitle("Qt Hello");
	resize(w, h);

    auto* canvas = new Canvas(w, h, fps, 1, this);
	canvas -> setObjectName("canvas");

	auto* layout = new QVBoxLayout(this);
	layout -> setContentsMargins(0, 0, 0, 0);
	layout -> setSpacing(0);
	layout -> addWidget(canvas);

	canvas -> setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

	setLayout(layout);
}
