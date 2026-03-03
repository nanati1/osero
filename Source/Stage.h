#pragma once
#include "Object2D.h"
#include "Board.h"

class Stage : public Object2D
{
public:
	Stage();
	void Update()override;
	void Draw()override;
private:
	Board board;
	bool gameEnd = false;
	std::string result;
};