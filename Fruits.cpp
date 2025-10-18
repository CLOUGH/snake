#include "Food.h"
#include <ctime>

Fruits::Fruits():Food()
{
	time = 0*CLOCKS_PER_SEC;
	active = false;
}
const char & Fruits::timeRemainding()
{
	return time;
}
const bool & Fruits::is_active()
{
	return active;
}
void Fruits::draw(){
	Vector fruit = Food::postion();
	glColor3f(0.0f,0.0f,1.0f);
	glPointSize(10);
	glBegin(GL_POINTS);
	glVertex2f(fruit.x,fruit.y);
	glEnd();
}