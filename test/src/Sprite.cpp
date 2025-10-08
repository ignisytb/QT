#include "Sprite.h"
#include "Draw.h"
#include <QTransform>
#include <QDebug>

Sprite::Sprite(float x, float y, bool fixed) {
	setPos(x, y);
	
	size = 20;
	hp=100, maxhp=100, reghp=10;
	mp=100, maxmp=100, regmp=10;
	atk=1.0, def=1.0, spd=200.0, ang=0.0;
	this->fixed = fixed;
}

void Sprite::setPos(float x, float y) {
	this->x = x;
	this->y = y;
}

void Sprite::setRot(float ang) {
	if(ang > M_PI) {
		ang -= 2 * M_PI;
	}
	if(ang < -M_PI) {
		ang += 2 * M_PI;
	}

	this->ang = ang;
}

void Sprite::move(float dt, float dist) {
	if(dist==0){
		dist=this->spd*dt;
	}

	float dx = dist*qCos(ang), dy = dist*qSin(ang);
	setPos(this->x+dx, this->y+dy);
}

void Sprite::rotate(float dt, float ang) {
	if(ang > 0) {
		if(this->ang < (ang - M_PI)) {
			ang -= 2 * M_PI;
		}
	} else {
		if(this->ang > (ang + M_PI)) {
			ang += 2 * M_PI;
		}
	}

	float dang = this->ang - ang;
	setRot(this->ang - dang*(this->spd*dt/20));
}

void Sprite::update(float dt, bool ismove) {
	float rh=reghp*dt, rm=regmp*dt;
	hp = hp+rh>maxhp ? maxhp : hp+rh;
	mp = mp+rm>maxmp ? maxmp : mp+rm;
	
	if(!fixed && ismove){
		move(dt);
	}
}

void Sprite::draw(QPainter* p) {
	// Player Skin
	p->save();
	p->setPen(Qt::NoPen);
	p->setBrush(QColor("#FFF"));
	
	QTransform tr;
	tr.translate(x, y);
	tr.rotate(qRadiansToDegrees(ang));
	p->setTransform(tr, false);
	p->drawRect(QRectF(-size, -size, 2*size, 2*size));
	p->restore();

	statusbar(p);
}

void Sprite::statusbar(QPainter* p, int stroke, int gap, int smore) {
	int sang=180, eang=360, cang=315, arcgap=2;
	float pang, ext, deltaDeg1, deltaDeg2;
	QPainterPath path1, path2, pathb1, pathb2;
	QRect rhp;

	ext = smore * 0.5;
	deltaDeg1 = qRadiansToDegrees(ext/float(size+gap));

	ext = arcgap * 0.5;
	deltaDeg2 = qRadiansToDegrees(ext/float(size+gap));

	rhp = QRect(x-size-gap, y-size-gap, 2*(size+gap), 2*(size+gap));
	pang = (cang-sang)*(hp/maxhp);

	if((int) pang != 0){
		path1.arcMoveTo(rhp, cang-deltaDeg2);
		path1.arcTo(rhp, cang-deltaDeg2, -pang+deltaDeg2);
	}
	pathb1.arcMoveTo(rhp, cang+deltaDeg1);
	pathb1.arcTo(rhp, cang+deltaDeg1, -(cang-sang)-2*deltaDeg1);
	
	rhp = QRect(x-size-gap, y-size-gap, 2*(size+gap), 2*(size+gap));
	pang = (eang-cang)*(mp/maxmp);

	if((int) pang != 0){
		path2.arcMoveTo(rhp, cang+deltaDeg2);
		path2.arcTo(rhp, cang+deltaDeg2, pang-deltaDeg2);
	}
	pathb2.arcMoveTo(rhp, cang-deltaDeg1);
	pathb2.arcTo(rhp, cang-deltaDeg1, (eang-cang)+2*deltaDeg1);

	p->setBrush(Qt::transparent);
	p->setPen(QPen(QColor("#FFFFFF"), stroke+smore, Qt::SolidLine, Qt::FlatCap, Qt::MiterJoin));
	p->drawPath(pathb1);
	p->drawPath(pathb2);
	
	p->setPen(QPen(QColor("#Da1727"), stroke, Qt::SolidLine, Qt::FlatCap, Qt::RoundJoin));
	p->drawPath(path1);
	p->setPen(QPen(QColor("#1831D9"), stroke, Qt::DashLine, Qt::FlatCap, Qt::RoundJoin));
	p->drawPath(path2);
}

void Sprite::damage(float dmg) {
	hp = hp > dmg ? hp-dmg : 0;
}

void Sprite::mamage(float dmg) {
	mp = mp > dmg ? mp-dmg : 0;
}