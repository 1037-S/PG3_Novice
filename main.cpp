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
	
	//// キー入力結果を受け取る箱
	//char keys[256] = { 0 };
	//char preKeys[256] = { 0 };

	//// ウィンドウの×ボタンが押されるまでループ
	//while (Novice::ProcessMessage() == 0) {
	//	// フレームの開始
	//	Novice::BeginFrame();

	//	// キー入力を受け取る
	//	memcpy(preKeys, keys, 256);
	//	Novice::GetHitKeyStateAll(keys);

	//	///
	//	/// ↓更新処理ここから
	//	///
	//	

	//	///
	//	/// ↑更新処理ここまで
	//	///

	//	///
	//	/// ↓描画処理ここから
	//	///


	//	
	//	///
	//	/// ↑描画処理ここまで
	//	///

	//	// フレームの終了
	//	Novice::EndFrame();

	//	// ESCキーが押されたらループを抜ける
	//	if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
	//		break;
	//	}
	//}

	gameManager->~GameManager();

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
