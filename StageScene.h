#pragma once
#include "IsScene.h"

class StageScene : public IsScene{

public:

	void Initalize() override;
	void Update(char* keys, char* preKeys) override;
	void Draw() override;
};