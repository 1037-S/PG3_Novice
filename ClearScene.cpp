#include "ClearScene.h"
#include <Novice.h>

void ClearScene::Initalize() {}

void ClearScene::Update(char* keys, char* preKeys) {

	// スペースで次のシーンへ
	// スペースキーで次のシーンへ
	if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {

		SceneNo = TITLE;
	}
}

void ClearScene::Draw() {
	Novice::ScreenPrintf(0, 0, "Curernt Scene : Clear");
	Novice::ScreenPrintf(0, 30, "Push Space : Next Scene");
}