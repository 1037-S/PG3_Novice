#pragma once

#include "IsScene.h"

//クリアシーン
class ClearScene : public IsScene {

public:
	void Initalize() override;
	void Update(char* keys, char* preKeys) override;
	void Draw() override;
};