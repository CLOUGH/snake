#include "Snake.h"
#include "Food.h"
#include "Score.h"
#include <windows.h>
#include <string>
#include <ctime> 

void drawText(const char *text, int length, int x,int y);
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//									Global Variables and Objects										////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
GLfloat windowWidth,windowHeight;
int timer =300;
Snake snake = Snake(&windowWidth,&windowHeight);
Food food = Food();
Fruits fruit = Fruits();
Score score = Score();
bool pause =false;

/*glut call-back function to draw the scene in the window*/
void RenderScene()
{
	bool snakeAteFood = false;

	glClearColor(0.0f,0.0f,0.0f,1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	snake.move();
	if(snake.collide())
	{	/* If the snake collide reset the snake to the starting position
		*  get new food for the snake
		*  reset the timer
		*/
		snake.reset();
		food.newFood();
		timer = 300;
		score.reset();
	}

	snake.draw();
	food.draw();
	
	// Test if the snake ate the food 
	if(snake.eat(food))
	{
		score.add(1);
		timer += timer>50? -10 : 0;  // the timer is lock at 0.05 milliseconds 
	}

	// Displays the score 
	glColor3f(1.0f,1.0f,0);
	drawText(score.currentScore(),strlen(score.currentScore()),0,98);
	drawText(score.highestScore(),strlen(score.highestScore()),100-strlen(score.highestScore()),98);
	glColor3f(1,0,0);
	
	glutSwapBuffers();	
}

/*The change size glut callback function*/
void ChangeSize(int width, int height){
	GLfloat aspectRatio;
	GLfloat nRange = 680.0f;
	if(height==0)
		height=1;
	glViewport(0,0,width,height);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	if(width<=height)
	{
		aspectRatio = (GLfloat)height/(GLfloat)width;
		windowWidth =nRange;
		windowHeight=nRange*aspectRatio;
		glOrtho(-windowWidth,windowWidth,-windowHeight,windowHeight,-1,1);
	}else{
		aspectRatio = (GLfloat)width/(GLfloat)height;
		windowWidth =nRange*aspectRatio;
		windowHeight=nRange;
		glOrtho(-windowWidth,windowWidth,-windowHeight,windowHeight,1,-1);
	}
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}
void Timer(int update)
{
	/*The way in which this snake game works to give you the illusion that the game 
	* speeding up the more your food the snake eat, is by changing the speed of the renders*/ 
	if(pause==false)
		glutPostRedisplay();
	glutTimerFunc(timer, Timer, 1);
}
/*input functions*/
void SpecialKeys(int key,int x, int y){
	if(key == GLUT_KEY_UP && pause == false)
		snake.update(0,1);
	else if(key == GLUT_KEY_DOWN && pause == false)
		snake.update(0,-1);
	else if(key==GLUT_KEY_RIGHT && pause == false)
		snake.update(1,0);
	else if(key==GLUT_KEY_LEFT && pause == false)
		snake.update(-1,0);
}
void processNormalKeys(unsigned char key, int x, int y) {

	if (key == 27)			// ESC key
		pause = pause== false?true:false;
}

/*Main of the program*/ 
int main(int argc, char * argv[])
{
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_RGBA| GLUT_DOUBLE);
	glutInitWindowSize(780,600);
	glutCreateWindow("Snake"); 
	glutReshapeFunc(ChangeSize);
	glutDisplayFunc(RenderScene);	
	glutTimerFunc(100,Timer,1);		
	glutSpecialFunc(SpecialKeys);
	glutKeyboardFunc(processNormalKeys); 
	/*window or glut main loop in which the previously defined callback function will be used over and over again 
	* until the user quit or the program crashes*/
	glutMainLoop();
	return 0;
}

/*At the time i did not know how to display text in opengl so this function was borrowed from some guy on 
* youtube*/ 
void drawText(const char *text, int length, int x,int y){
	/*What the function does is  create a new orthographic projection that will be placed on top of 
	the previous projection. Then uses glut standard bitmap character library to display the text inputted.*/
	glMatrixMode(GL_PROJECTION);
	double *matrix = new double[20];	// Variable to store the previous projection matrix
	glGetDoublev(GL_PROJECTION_MATRIX,matrix); // Copy the matrix in the variable
	// Load a new matrix and set it up
	glLoadIdentity(); 
	glOrtho(0,100,0,100,5,-5);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glPushMatrix();
	glLoadIdentity();
	glRasterPos2i(x,y);
	for(int i=0; i<length;i++){
		glutBitmapCharacter(GLUT_BITMAP_8_BY_13,text[i]);
	}
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	// Load back the saved matrix
	glLoadMatrixd(matrix);
	glMatrixMode(GL_MODELVIEW);
	delete [] matrix;
}