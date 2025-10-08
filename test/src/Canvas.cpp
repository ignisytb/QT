#include "Canvas.h"
#include "Draw.h"

Canvas :: Canvas(int w, int h, int fps, int nplayer, QWidget* parent) : QWidget(parent) {
	this->fps = fps;
	this->nplayer = nplayer;
	this->nmonster = 4;
	this->w = w;
	this->h = h;
	resize(w, h);
	setFocusPolicy(Qt::StrongFocus);

	chlist = new Sprite*[nplayer];
	chlist[0] = new Sprite(float(w)/2, float(h)/2, false);

	monlist = new Monster*[nmonster];
	monlist[0] = new Monster(0, 0);
	monlist[1] = new Monster(w, 0);
	monlist[2] = new Monster(0, h);
	monlist[3] = new Monster(w, h);

	Q_ASSERT(fps > 0);
	timer.setTimerType(Qt::PreciseTimer);
	clock.start();
	
	connect(&timer, &QTimer::timeout, this, [this]() {
		const double dt = clock.restart() / 1000.0;
		t = dt;
		tot_t += dt;

		if(pos.ry() != -1 && keys.contains(Qt::Key_W)) {
			pos.ry() += -1;
		}
		if(pos.ry() != 1 && keys.contains(Qt::Key_S)) {
			pos.ry() += 1;
		}
		if(pos.rx() != -1 && keys.contains(Qt::Key_A)) {
			pos.rx() += -1;
		}
		if(pos.rx() != 1 && keys.contains(Qt::Key_D)) {
			pos.rx() += 1;
		}

		update();
	});

	timer.start(1000 / fps);
}

void Canvas::keyPressEvent(QKeyEvent* e) {
	keys.insert(e->key());
}

void Canvas::keyReleaseEvent(QKeyEvent* e) {
	keys.remove(e->key());
}


void Canvas::paintEvent(QPaintEvent*) {
	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing, true);
	p.setPen(Qt::NoPen);
	p.setBrush(Qt::black);
	p.drawRect(QRect(0, 0, width(), height()));

	bool ismove = false;

	//UserInteraction
	if(pos.rx()!=0 || pos.ry()!=0){
		double angle = qAtan2(pos.ry(), pos.rx());
		chlist[0]->rotate(t, angle);
		ismove = true;

		pos.rx() = 0;
		pos.ry() = 0;
	}

	//Update
	for(int i=0;i<nplayer;i++){
		chlist[i]->update(t, ismove);
	}
	for(int i=0;i<nmonster;i++){
		monlist[i]->update(t, chlist[0]);
	}

	//Draw
	for(int i=0;i<nmonster;i++){
		monlist[i]->draw(&p);
	}
	for(int i=0;i<nplayer;i++){
		chlist[i]->draw(&p);
	}

}