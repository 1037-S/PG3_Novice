#pragma once

#include "IsScene.h"

class TitleScene : public IsScene{

public:

	void Initalize() override;
	void Update(char* keys, char* preKeys) override;
	void Draw() override;
};