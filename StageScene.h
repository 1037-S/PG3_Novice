#pragma once
#include "IsScene.h"
#include "InputHandele.h"
#include "Player.h"
#include "Command.h"

class StageScene : public IsScene{

public:

	void Initalize() override;
	void Update(char* keys, char* preKeys) override;
	void Draw() override;
private:
	InputHandele* inputHandle_ = nullptr;
	ICommand* icommand_ = nullptr;
	Player* player_;
};