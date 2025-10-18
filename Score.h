#pragma once
class Score
{
private:
	int score;
	char charScore[10];
	char highScore[10];
	//char personalBest[10];
public:
	Score(void);
	void add(int points);
	void reset();
	const char string();
	char *highestScore();
	char *currentScore();
	~Score(void);
};

