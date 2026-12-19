#pragma once
#include "Command.h"

class InputHandele
{
public:
	ICommand* HandleInput();

	void  AssingMoveLeftCommand2PressA();
	void  AssingMoveRightCommand2PressD();
private:
	ICommand* prassKeyD_;
	ICommand* prassKeyA_;
};

