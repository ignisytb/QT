#include "Canvas.h"
#include <QPainter>

Canvas::Canvas(int w, int h, int fps, QWidget* parent) : QWidget(parent) {
	this->w = w;
	this->h = h;
	this->fps = fps;
	resize(w, h);
	setFocusPolicy(Qt::StrongFocus);

	maincharacter = new Playable(width()/2, height()/2, Character::DefaultStatus);

	timer.setTimerType(Qt::PreciseTimer);

	connect(&timer, &QTimer::timeout, this, [this]() {
		const double dt = clock.restart() / 1000.0;
		t = dt;
		runtime += dt;

		maincharacter->keyboardinteraction(keys);

		update();
	});

	clock.start();
	timer.start(1000 / fps);
}

void Canvas::paintEvent(QPaintEvent* ) {
	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing, true);
	fill(&p, Qt::black);

	maincharacter->update(t);
	maincharacter->draw(&p);
}

void Canvas::fill(QPainter* p, QColor c) {
	p->save();
	p->setBrush(c);
	p->setPen(Qt::NoPen);

	p->drawRect(QRect(0,0,w,h));
	p->restore();
}