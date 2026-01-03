#ifndef TIMER_H
#define TIMER_H

#include "raylib.h"  

// Header file for Timer class

class Timer {
public:
	Timer(int x, int y, int rad, int initTime, int speed);
	~Timer();

	void updateTimer();
	void DrawTimer();
	int getTimeLeft() const;

private:	// Area for Timer class variables
	int initTime;
	int permTime;
	int speed;
	int counter;
	int x, y, rad;
	Color timerColor;
};

#endif
