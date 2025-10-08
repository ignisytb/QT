#include "MainWindow.h"
#include "Canvas.h"
#include <QWidget>
#include <QVBoxLayout>

MainWindow :: MainWindow(int w, int h, int fps, QWidget* parent)
	: QWidget(parent)
{
	setWindowTitle("ESCORT");
	resize(w, h);

	auto* canvas = new Canvas(w, h, fps, this);
	
	auto* layout = new QVBoxLayout(this);
	layout->setContentsMargins(0,0,0,0);
	layout->setSpacing(0);
	layout->addWidget(canvas);

	setLayout(layout);
}