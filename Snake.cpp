#include "Snake.h"
#include <iostream>
#include <ctime>
#include <cmath>

Snake::Snake(GLfloat *width,GLfloat *height)
{
	snake = new Vector[10];
	snakeSize = 10;
	changeSnake(0,0.0,0.0,1,0);
	snakeRear = 0;
	windowWidth = width;
	windowHeight = height;
	add();add();
}
Snake::~Snake(void)
{
	delete [] snake;
}
Snake::Snake(const Snake & copySnake)
{
	snake = new Vector[copySnake.snakeSize];
	snakeSize = copySnake.snakeSize;
	*snake =  *copySnake.snake;
	snakeRear = copySnake.snakeRear;
}
void Snake::move()
{
	short space = 4;
	bool head = 0;
	snake[head].x = (snake[head].xDir != 0) ? (snake[head].x + (snakeSquareSize + space)*snake[head].xDir) : (snake[head].x);
	snake[head].y = (snake[head].yDir != 0) ? (snake[head].y + (snakeSquareSize + space)*snake[head].yDir) : (snake[head].y);

	if(snakeRear > 0)
	{
		short currentXDir, currentYDir, prevXDir = snake[head].xDir, prevYDir = snake[head].yDir;
		for(int i =1; i <= snakeRear; i++)
		{
			snake[i].x = (snake[i].xDir != 0) ? (snake[i].x + (snakeSquareSize + space)*snake[i].xDir) : (snake[i].x);
			snake[i].y = (snake[i].yDir != 0) ? (snake[i].y + (snakeSquareSize + space)*snake[i].yDir) : (snake[i].y);

			currentXDir = snake[i].xDir;
			currentYDir = snake[i].yDir;
			snake[i].xDir = prevXDir;
			snake[i].yDir = prevYDir;
			prevXDir = currentXDir;
			prevYDir = currentYDir;

		}
	}
}
void Snake::draw()
{
	glColor3f(0.0f,1.0f,0.0f);
	for(int i =0;i<(snakeRear+1);i++)
	{
		glRectf(snake[i].x,snake[i].y,snake[i].x-snakeSquareSize,snake[i].y-snakeSquareSize);
	}
}
void Snake::changeSnake(short section,float x,float y, short xDir, short yDir)
{
	if(snakeSize >0)
	{
		snake[section].x = x;
		snake[section].y = y;
		snake[section].xDir = xDir;
		snake[section].yDir = yDir;
	}
	else{
		std::cerr << "Error!!! Initialize before use";
		exit(1);
	}
}
void Snake::add(){
	const int bodySpace = 4;
	if(snakeRear==snakeSize-1){
		// Copy the current snake in copySnake and creat a larger snake
		Vector *copySnake = new Vector[snakeSize];
		for(int i = 0; i<snakeRear+1; i++)
			copySnake[i] = snake[i];
		delete [] snake;
		snake = new Vector[snakeSize+10];
		snakeSize = snakeSize+10;
		for(int i = 0; i<snakeRear+1; i++){
			snake[i] = copySnake[i];
		}
	}
	//
	snake[snakeRear+1].x = snake[snakeRear].x - snake[snakeRear].xDir * (bodySpace+snakeSquareSize);
	snake[snakeRear+1].xDir = snake[snakeRear].xDir;
	snake[snakeRear+1].y = snake[snakeRear].y - snake[snakeRear].yDir * (bodySpace+snakeSquareSize);
	snake[snakeRear+1].yDir = snake[snakeRear].yDir;
	snakeRear = snakeRear+1; 
}
void Snake::update(short x, short y){
	const short space = 4;

	if((x!=0 && y==0)||(y!=0 && x==0)){
		if((snake[0].xDir == 0 && x!=0)||(snake[0].yDir == 0 && y!=0))	
		{
			snake[0].xDir = x;	// change the head's direction to the x direction
			snake[0].yDir = y;	// change the head's direction to the y direction
		}		
	}
}
bool Snake::collide()
{	
	int width = int(*windowWidth)%snakeSquareSize ==0?*windowWidth : (abs(int(*windowWidth)/snakeSquareSize)*snakeSquareSize)+snakeSquareSize;
	int height = int(*windowHeight)%snakeSquareSize ==0?*windowHeight : (abs(int(*windowHeight)/snakeSquareSize)*snakeSquareSize)+snakeSquareSize;
	for(int i=1; i<snakeRear+1;i++){
		if(snake[0].x == snake[i].x && snake[0].y==snake[i].y)
			return true;
		else if (snake[0].x >width+1 || snake[0].x < 0-width+snakeSquareSize || snake[0].y>height+1 ||snake[0].y <0-height+snakeSquareSize)
			return true;
	}
	return false;
}
void Snake::reset(){
	float sec = 2.0;
	clock_t delay = sec * CLOCKS_PER_SEC;
	clock_t start = clock();
	clock_t flash = 0.5*CLOCKS_PER_SEC + start;
	while(clock()-start < delay){
		if(clock()-start == flash)
		{
			clock_t current = clock();
			flash += 0.5*CLOCKS_PER_SEC;
			while(clock()-current<CLOCKS_PER_SEC*0.5){
				draw();
				glutSwapBuffers();
			}
			glutSwapBuffers();
		}
		
		
	}
	delete [] snake;
	snake = new Vector[10];
	snakeSize = 10;
	changeSnake(0,0.0,0.0,1,0);
	snakeRear = 0;
	add();add();
}
bool Snake::eat(Food & food){

	if(( snake[0].x-snakeSquareSize-2 <= food.postion().x && snake[0].x+2 >= food.postion().x) &&
		(snake[0].y-snakeSquareSize-2 <= food.postion().y && snake[0].y+2 >= food.postion().y))
	{
		food.newFood();
		add();
		return true;
	}
	return false;
}