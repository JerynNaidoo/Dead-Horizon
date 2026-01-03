#ifndef PROGRESSBAR_H
#define PROGRESSBAR_H

#include "raylib.h"
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

//creates a template to take in two types of questions: main and pathway questions, depending on the current index
template<typename QuestionContainer>
class ProgressBar {
	//access modifiers
private:
	Rectangle bounds;
	Color baseColor;
	Color fillColor;
	const QuestionContainer& questions; //takes in the relevant question from either main or pathway vector to either add/remove progress
	int currentIndex;
	string label;

public:
	ProgressBar(float x, float y, float w, float h, Color base, Color fill, //constructor, setting default values
		const QuestionContainer& qs, string lbl = "") :
		bounds{ x, y, w, h }, baseColor(base), fillColor(fill),
		questions(qs), currentIndex(0), label(lbl) {
	}

	//getter methods to access the draw positions for the rectangles
	float GetX() const { return bounds.x; }
	float GetY() const { return bounds.y; }
	float GetWidth() const { return bounds.width; }
	float GetHeight() const { return bounds.height; }


	void Draw() const {
		DrawRectangleRec(bounds, baseColor);

		if (questions.size() > 0) {
			//calculate the width of the rectangles based on the number of questions and specified width to divide into equal progression segments
			float progressWidth = bounds.width * (static_cast<float>(currentIndex) / questions.size());
			DrawRectangle(bounds.x, bounds.y, progressWidth, bounds.height, fillColor);
		}

		DrawRectangleLinesEx(bounds, 2.0f, BLACK);

		//adds "PROGRESS..." to the left of the bar
		if (!label.empty()) {
			int labelWidth = MeasureText(label.c_str(), 16);
			DrawText(label.c_str(),
				bounds.x + 10,
				bounds.y + 4,
				16, BLACK);
		}
	}

	//operator overloading
	//moves the current question index to the next, adding one equally sized segment
	ProgressBar& operator++() {
		if (currentIndex < questions.size() - 1) currentIndex++;
		return *this;
	}

	//returns to the previous question, removing one equally sized segment
	ProgressBar& operator--() {
		if (currentIndex > 0) currentIndex--;
		return *this;
	}

	//skips ahead by a specific count of questions
	ProgressBar& operator+=(int amount) {
		currentIndex = min(currentIndex + amount, static_cast<int>(questions.size()) - 1);
		return *this;
	}

	//jumps back by a specific count of questions
	ProgressBar& operator-=(int amount) {
		currentIndex = max(currentIndex - amount, 0);
		return *this;
	}

	//gets the current question
	int GetCurrentIndex() const {
		return currentIndex;
	}

	//gets the total number of questions in the specific question vector
	int GetTotalQuestions() const {
		return static_cast<int>(questions.size());
	}
};

#endif