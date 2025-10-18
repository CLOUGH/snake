#ifndef FOODS_H_
#define FOODS_H_
#include "Vector.h"
#include <GL\freeglut.h>
class Food
{
private:
	Vector food;
public:
	Food();
	void newFood();
	virtual void draw();
	const Vector & postion();
};

class Fruits : public Food
{
private:
	int time;
	bool active;
public:
	Fruits();
	const char & timeRemainding();
	const bool & is_active();
	virtual void draw();
};
#endif