#include "TitleScene.h"
#include <Novice.h>

void TitleScene::Initalize() {}

void TitleScene::Update(char* keys, char* preKeys) {

	// スペースキーで次のシーンへ
	if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
		
		SceneNo = STAGE;
	}
}

void TitleScene::Draw() {

	Novice::ScreenPrintf(0, 0, "Curernt Scene : Title");
	Novice::ScreenPrintf(0, 30, "Push Space : Next Scene");
}


