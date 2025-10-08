#include "Monster.h"
#include "Draw.h"

Monster :: Monster(float x, float y) : Sprite(x, y, false) {
	size=10;
	hp=100, maxhp=100, reghp=10;
	mp=100, maxmp=100, regmp=10;
	atk=1.0, def=1.0, spd=100.0, ang=0.0;
}

void Monster::update(float dt, Sprite* target) {
	float dx=target->x-x, dy=target->y-y;
	float ang = qAtan2(dy, dx);

	rotate(dt, ang);
	move(dt);
}

void Monster::draw(QPainter* p) {
	p->save();
	p->setPen(Qt::NoPen);
	p->setBrush(Qt::red);
	
	QTransform tr;
	tr.translate(x, y);
	tr.rotate(qRadiansToDegrees(ang));
	p->setTransform(tr, false);
	p->drawRect(QRectF(-size, -size, 2*size, 2*size));
	p->restore();

	statusbar(p, 8, 20, 4);
}