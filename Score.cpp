#include "Score.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
using namespace std;

Score::Score()
{
	ifstream fin;
	fin.open("Score.dat",ios::in |ios::binary);
	if(fin.is_open())
	{
		fin.read((char *) highScore,sizeof highScore);
	}
	else{
		strcpy_s(highScore,"0");
	}
	fin.close();
	score = 0;
	_itoa_s(score,charScore,10);
}
Score::~Score(void)
{
	if(atoi(highScore)<score){
		ofstream fout;
		fout.open("Score.dat",ios::out|ios::binary);
		if(fout.is_open())
		{
			fout.write((char *)charScore,sizeof charScore);
		}
		else
		{
			cerr<<"Error will opening file!!";
			exit(1);
		}
	}
}
void Score::add(int points){
	score +=points;
	_itoa_s(score,charScore,10);
}
void Score::reset(){
	
	if(atoi(highScore)<score){
		cout << "true\n";
		ofstream fout;
		fout.open("Score.dat",ios::out|ios::binary);
		if(fout.is_open())
		{
			fout.write((char *)charScore,sizeof charScore);
		}
		else
		{
			cerr<<"Error will opening file!!";
			exit(1);
		}
		fout.close();
		_itoa_s(score,highScore,10);
	}
	ifstream fin;
	fin.open("Score.dat",ios::in |ios::binary);
	if(fin.is_open())
	{
		fin.read((char *) highScore,sizeof highScore);
	}
	else{
		strcpy_s(highScore,"0");
	}
	fin.close();	
	score=0;
	strcpy_s(charScore,"0");

}
char *Score::highestScore()
{
	return highScore;
}
char *Score::currentScore(){
	return charScore;
}