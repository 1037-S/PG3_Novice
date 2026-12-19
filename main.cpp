#include <Novice.h>
//#define _USE_MATH_DEFINES
#include "GameManager.h"

const char kWindowTitle[] = "LE2C_03_イトイ_シュウト";


// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	GameManager* gameManager = new GameManager();

	gameManager->Run();

	gameManager->~GameManager();

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
