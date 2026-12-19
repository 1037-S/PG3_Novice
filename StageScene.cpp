#include "StageScene.h"
#include <Novice.h>

void StageScene::Initalize() {
	inputHandle_ = new InputHandele();

	inputHandle_->AssingMoveRightCommand2PressD();
	inputHandle_->AssingMoveLeftCommand2PressA();

	player_ = new Player();
	player_->Initialize();
}

void StageScene::Update(char* keys, char* preKeys) {


	icommand_ = inputHandle_->HandleInput();

	if (this->icommand_)
	{
		icommand_->Exec(*player_);
	}
	// スペースキーで次のシーンへ
	// スペースキーで次のシーンへ
	if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {

		SceneNo = CLEAR;
	}

	player_->Update();
}

void StageScene::Draw() {

	Novice::ScreenPrintf(0, 0, "Curernt Scene : Stage");
	Novice::ScreenPrintf(0, 30, "Push Space : Next Scene");
	player_->Draw();
}