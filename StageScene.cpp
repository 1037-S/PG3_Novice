#include "StageScene.h"
#include <Novice.h>

void StageScene::Initalize() {}

void StageScene::Update(char* keys, char* preKeys) {

	// スペースキーで次のシーンへ
	// スペースキーで次のシーンへ
	if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {

		SceneNo = CLEAR;
	}
}

void StageScene::Draw() {

	Novice::ScreenPrintf(0, 0, "Curernt Scene : Stage");
	Novice::ScreenPrintf(0, 30, "Push Space : Next Scene");
}