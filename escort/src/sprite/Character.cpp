#include "Character.h"
#include <math.h>

Character::Character(float x, float y, Status stat) : RigidSprite(x, y) {
	status = stat;
}

void Character::move(float dt) {
	pos.x += dt*status.spd*cos(pos.ang);
	pos.y += dt*status.spd*sin(pos.ang);
}

void Character::rotate(float dt, float ang) {
	if(ang > 0) {
		if(pos.ang < (ang - M_PI)) {
			ang -= 2 * M_PI;
		}
	} else {
		if(pos.ang > (ang + M_PI)) {
			ang += 2 * M_PI;
		}
	}

	float dang = pos.ang - ang;
	setRotate(pos.ang - dang*(status.spd*dt/20));
}

void Character::damage(float dmg) {

}

void Character::mamage(float dmg) {

}

void Character::update(float dt) {
	rotate(dt, trgang);
	move(dt);
}