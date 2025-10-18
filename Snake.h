#pragma once
#include <iostream>
#include <GL\freeglut.h>
#include "Vector.h"
#include "Food.h"

class Snake
{
private:
	GLfloat *windowWidth;
	GLfloat *windowHeight;
	Vector *snake;
	int snakeSize;
	int snakeRear;
	static const int snakeSquareSize = 30;
	void changeSnake(short section,float x,float y, short xDir, short yDir);
public:	
	Snake(GLfloat *windowWidth,GLfloat *windowHeight);
	~Snake(void);
	Snake(const Snake & copySnake);
	void move();
	bool collide();
	void reset();
	void draw();
	void add();
	void update(short x, short y);
	bool eat(Food & food);
	const int rear()const{return snakeRear;}
};

