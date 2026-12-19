#include "InputHandele.h"
#include <Novice.h>

ICommand* InputHandele::HandleInput()
{
	if (Novice::CheckHitKey(DIK_D))
	{
		return prassKeyD_;
	}
	if (Novice::CheckHitKey(DIK_A))
	{
		return prassKeyA_;
	}

    return nullptr;
}

void InputHandele::AssingMoveLeftCommand2PressA()
{
	ICommand* command = new MoveLeftCommand();
	this->prassKeyA_ = command;
}

void InputHandele::AssingMoveRightCommand2PressD()
{
	ICommand* command = new MoveRightCommand();
	this->prassKeyD_ = command;
}
