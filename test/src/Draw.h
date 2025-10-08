#pragma once
#include <QPainter>
#include <QtMath>

void drawCircle(QPainter* p, int cx, int cy, int r, QColor innerColor);
void drawCircle(QPainter* p, int cx, int cy, int r, QColor innerColor, QColor lineColor, int stroke);