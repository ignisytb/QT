#pragma once
#include <QWidget>
#include <QTimer>
#include <QElapsedTimer>
#include <QKeyEvent>
#include <QFocusEvent>
#include <QSet>
#include "sprite/Playable.h"

class Canvas : public QWidget {
public:
	Canvas(int, int, int fps, QWidget* parent=nullptr);
	~Canvas(){};

protected:
	void paintEvent(QPaintEvent*) override;
	void keyPressEvent(QKeyEvent* e) override {
		keys.insert(e->key());
	};
	void keyReleaseEvent(QKeyEvent* e) override {
		keys.remove(e->key());
	};
	void focusOutEvent(QFocusEvent*) override {
		keys.clear();
	};
	void fill(QPainter* p, QColor c);

private:
	QTimer timer;
	QElapsedTimer clock;
	QSet<int> keys;
	double t=0.0, runtime=0.0;
	int fps, w, h;

	Playable* maincharacter;
};