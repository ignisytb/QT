#pragma once
#include <QWidget>
#include <QTimer>
#include <QElapsedTimer>
#include <QKeyEvent>
#include <QFocusEvent>
#include <QPoint>
#include <QSet>
#include "Sprite.h"
#include "Monster.h"

class Canvas : public QWidget {
public:
	Canvas(int w, int h, int fps=60, int nplayer=1, QWidget* parent = nullptr);
	~Canvas(){delete[](chlist); delete[](monlist);}

protected:
	void paintEvent(QPaintEvent*) override;
	void keyPressEvent(QKeyEvent*) override;
	void keyReleaseEvent(QKeyEvent*) override;
	void focusOutEvent(QFocusEvent*) override {
		//keys.clear();
	};

private:
	Sprite** chlist;
	Monster** monlist;
	QTimer timer;
	QElapsedTimer clock;
	QPoint pos;
	QSet<int> keys;
	double t = 0.0;
	double tot_t = 0.0;
	int fps, nplayer, nmonster, w, h;
};