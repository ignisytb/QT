#include "Playable.h"
#include <math.h>
#include <QTransform>

Playable::Playable(float x, float y, Status stat):Character(x, y, stat) {
	size=20;
}

void Playable::keyboardinteraction(QSet<int> keys) {
	status.spd = 0;

	int x=0, y=0;
	if(y!=-1 && keys.contains(Qt::Key_W)){
		y -= 1;
	}
	if(y!=1 && keys.contains(Qt::Key_S)){
		y += 1;
	}
	if(x!=-1 && keys.contains(Qt::Key_A)){
		x -= 1;
	}
	if(x!=1 && keys.contains(Qt::Key_D)){
		x += 1;
	}
	
	if(x!=0 || y!=0) {
		status.spd = status.defspd;
		trgang = atan2(y, x);
	}
}

void Playable::draw(QPainter* p) {
	p->save();
	p->setPen(Qt::NoPen);
	p->setBrush(QColor("#FFF"));
	QTransform tr;
	tr.translate(pos.x, pos.y);
	tr.rotate(qRadiansToDegrees(pos.ang));
	p->setTransform(tr);

	p->drawRect(QRect(-size, -size, size*2, size*2));
	p->restore();
}