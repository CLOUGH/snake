#include "Food.h"
#include <ctime>
#include <iostream>

float randomNumber(){
	static bool seed = false;
	short randNumber;
	if(seed == false){
		seed = true;
		srand(time(NULL));
	}
	else
		srand(rand());
	randNumber = rand() % 646;
	
	if(rand()%2 == 0)
		return randNumber;
	else
		return -1*randNumber;
}
Food::Food()
{
	food.x = randomNumber();
	food.y = randomNumber();
}
void Food::newFood(){
	food.x = randomNumber();
	food.y = randomNumber();
}
void Food::draw(){
	glColor3f(1.0f,0.0f,0.0f);
	glPointSize(5);
	glBegin(GL_POINTS);
	glVertex2f(food.x,food.y);
	glEnd();
}
const Vector & Food::postion(){
	return food;
}


