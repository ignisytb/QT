#include "Draw.h"
#include <QPainter>
#include <QtMath>

void drawCircle(QPainter* p, int cx, int cy, int r, QColor innerColor) {
	p->setBrush(innerColor);
	p->setPen(Qt::NoPen);
	p->drawEllipse(QPoint(cx, cy), r, r);
}

void drawCircle(QPainter* p, int cx, int cy, int r, QColor innerColor, QColor lineColor, int stroke) {
	p->setBrush(innerColor);
	
	QPen pen(lineColor);
	pen.setWidth(stroke);
	p->setPen(pen);

	p->drawEllipse(QPoint(cx, cy), r, r);
}