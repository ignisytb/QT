#include "Sprite.h"
#include <math.h>

Sprite::Sprite(float x, float y){
	pos.x = x;
	pos.y = y;
	pos.ang = 0;
}

Pos Sprite::getPos() {
	return pos;
}

void Sprite::setPos(float x, float y) {
	pos.x = x;
	pos.y = y;
}

void Sprite::setRotate(float ang) {
	if(ang > M_PI) {
		ang -= 2 * M_PI;
	}
	if(ang < -M_PI) {
		ang += 2 * M_PI;
	}

	pos.ang = ang;
}

float Sprite::distance(float x, float y) {
	return sqrt(pow(x-pos.x, 2) + pow(y-pos.y, 2));
}

void Sprite::toward(float x, float y) {
	pos.ang = atan2(y-pos.y, x-pos.x);
}
	
void Sprite::update(float dt) {

}

void Sprite::draw(QPainter* p) {

}