#include <Novice.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <stdio.h>
#include <corecrt_math.h>
#include <iostream>

struct Vecter2 {
	float x;
	float y;
};

struct Player{
	Vecter2 pos;
	float speed;
	float radius;
	Vecter2 move;
	bool isAlive1;
	int Life;
	int timer;
};

struct Enemy {
	Vecter2 pos;
	float radius;
	bool isAlive;
	int speed;
	int timer;
	int Life;
};

struct PlayerBullet {
	Vecter2 pos;
	float radius = 0.0f;
	float speed = 0;
	bool isShot = false;
	int isHit;
};

const char kWindowTitle[] = "GC1C_01_イトイ_シュウト";

enum Scene {
	TITLE,
	PLAY,
	GAMECLEAR,
	GAMEOVER,
};

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	//プレイヤー
	
	Player player = {
		.pos = {60.0f,680.0f},
		.speed = 5.0f,
		.radius = 15.0f,
		.move = {0.0f,0.0f},
		.isAlive1 = true,
		.Life = 0,
		.timer = 5,
	};



	//敵
	//Enemy enemy = {
	//.pos = { 0.0f,0.0f },
	//.radius = 120.0f,
    //.isAlive = true,
	//.speed = 2,
	//.timer = 120,
	//.Life = 0,
	//};
	Enemy enemy = {
	.pos = { 0.0f,0.0f },
	.radius = 120.0f,
	.isAlive = false,
	.speed = 2,
	.timer = 120,
	.Life = 0,
	};

	//プレイヤーの弾
	//Vecter2 playerBulletPos = { 0.0f ,0.0f };
	//bool isPlayerBulletShot = false;
	//int isHit = 0;

	PlayerBullet bullet = {
	.pos = {0.0f,0.0f},
	.isShot = false,
	.isHit = 0
	
	};
	

	//Scene
	Scene cuurrentScene = TITLE;
	int playScenePosY0 = 0;
	int playScenePosY1 = -720;
	int playSceneSpeed = 1;
	int movie = 0;




	//画像の初期化処理
	int grapHandle;
	int grapHandle1;
	int grapHandle2;
	int grapHandle3;
	int grapHandle4;
	int grapHandle5;
	int grapHandle6;
	//int grapHandle7;
	//int grapHandle8;
	//int grapHandle9;
	//int grapHandle10;
	//int grapHandle11;
	//int grapHandle12;
	//int grapHandle13;
	//int grapHandle14;
	//int grapHandle15;
	//int grapHandle16;
	int grapHandle17;
	int grapHandle18;
	int grapHandle19;

	//bgmの初期化処理
	//int audioHandle;
	//int bgmPlayHandle = -1;
	//int audioHandle1;
	//int bgmPlayHandle1 = -1;

	//画像をロード

	//ダメージエフェクト画像
	grapHandle = Novice::LoadTexture("./images/bossEnemy_damage.png");
	grapHandle4 = Novice::LoadTexture("./images/player_damage.png");
	//タイトル・ゲームクリア・ゲームオーバー画像
	grapHandle17 = Novice::LoadTexture("./images/titleScene.png");
	grapHandle18 = Novice::LoadTexture("./images/GAME CLEAR Scece.png");
	grapHandle19 = Novice::LoadTexture("./images/GAME OVER Scene.png");

	//プレイ背景画像
	grapHandle1 = Novice::LoadTexture("./images/bg.png");
	grapHandle2 = Novice::LoadTexture("./images/bg.png");
	//プレイヤー画像
	grapHandle3 = Novice::LoadTexture("./images/player.png");
	grapHandle5 = Novice::LoadTexture("./images/beamBullet.png");
	//敵画像
	grapHandle6 = Novice::LoadTexture("./images/bossEnemy.png");
	//grapHandle15 = Novice::LoadTexture("./images/enemyBullet.png");

	//その他の画像
	//grapHandle7 = Novice::LoadTexture("./images/up.png");
	//grapHandle8 = Novice::LoadTexture("./images/left.png");
	//grapHandle9 = Novice::LoadTexture("./images/dowm.png");
	//grapHandle10 = Novice::LoadTexture("./images/right.png");
	//grapHandle11 = Novice::LoadTexture("./images/m.png");
	//grapHandle12 = Novice::LoadTexture("./images/o.png");
	//grapHandle13 = Novice::LoadTexture("./images/v.png");
	//grapHandle14 = Novice::LoadTexture("./images/e.png");
	//grapHandle15 = Novice::LoadTexture("./images/BULLET_moji.png");
	//grapHandle16 = Novice::LoadTexture("./images/z.png");

	//サウンド

	//audioHandle = Novice::LoadAudio("./Sounds/famiconbugiugi.mp3");
	//audioHandle1 = Novice::LoadAudio("./Sounds/8-bit_Aggressive1.mp3");

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///
		Vecter2 distance = { (bullet.pos.x - enemy.pos.x) * (bullet.pos.x - enemy.pos.x) ,(bullet.pos.y - enemy.pos.y) * (bullet.pos.y - enemy.pos.y) };
		Vecter2 distance1 = { (enemy.pos.x - player.pos.x) * (enemy.pos.x - player.pos.x) ,(enemy.pos.y - player.pos.y) * (enemy.pos.y - player.pos.y) };

		//正規化後のベクトル

		float newX = player.move.x;
		float newY = player.move.y;
		//ベクトル(x,y)の長さ

		float length = sqrtf(player.move.x * player.move.x + player.move.y * player.move.y);
		switch (cuurrentScene)
		{

		case TITLE:
			if (keys[DIK_SPACE] == !preKeys[DIK_SPACE]) {
				cuurrentScene = PLAY;
				playScenePosY0 = 0;
				playScenePosY1 = -720;
				enemy.Life = 1;
				player.Life = 5;
				player.pos = { 320.0f ,680.0f };
				enemy.pos = { 210.0f,200.0f };
				//Novice::StopAudio(bgmPlayHandle);
			//} else if (!Novice::IsPlayingAudio(bgmPlayHandle)) {
				//bgmPlayHandle = Novice::PlayAudio(audioHandle, true, 1);
			}

			break;


		case PLAY:
			movie += 5;
			playScenePosY0 = playScenePosY0 + playSceneSpeed
				;if (playScenePosY0 >= 720) {
				playScenePosY0 = -720;
			}
			playScenePosY1 = playScenePosY1 + playSceneSpeed
				;if (playScenePosY1 >= 720) {
				playScenePosY1 = -720;
			}
			player.move.x = 0;
			player.move.y = 0;

			if (keys[DIK_RIGHT]) {
				player.move.x = 1;
			}
			if (keys[DIK_LEFT]) {
				player.move.x = -1;
			}
			if (keys[DIK_DOWN]) {
				player.move.y = 1;
			}
			if (keys[DIK_UP]) {
				player.move.y = -1;
			}
			/// プレイヤー座標を固定
			if (player.pos.x > 590 - player.radius) {
				player.pos.x = 590 - player.radius;
			}
			if (player.pos.x < 50) {
				player.pos.x = 50;
			}
			if (player.pos.y < 50) {
				player.pos.y = 50;
			}
			if (player.pos.y > 650 - player.radius) {
				player.pos.y = 650 - player.radius;
			}

			//長さが0出ない場合に各成分を削る。長さが0の場合は元のベクトルのまま
			if (length != 0.0f) {
				newX = player.move.x / length;
				newY = player.move.y / length;
			}
			//正規化後のベクトルにスピードを掛けたものを、矩形の中心座標に足す
			player.pos.x += newX * player.speed;
			player.pos.y += newY * player.speed;

			///敵の図形の移動させる
			enemy.pos.x = enemy.pos.x + enemy.speed;
			if (enemy.pos.x >= 590 - 100) {
				enemy.speed = enemy.speed * +-1;
			}
			if (enemy.pos.x <= 120)
			{
				enemy.speed = enemy.speed * +-1;
			}

		
			//弾の処理
			//特定のキーが押されたら発射
			if (keys[DIK_Z] && !preKeys[DIK_Z] && bullet.isShot == false) {
				bullet.isShot = true;
				bullet.pos.x = player.pos.x + 15;
				bullet.pos.y = player.pos.y;
				bullet.isHit = 1;
			}
			if (bullet.isShot) {
				bullet.pos.y = bullet.pos.y - 30;
				if (bullet.pos.y + player.radius <= 0 || bullet.pos.y <= enemy.pos.x) {
					bullet.isShot = false;
				}
			} else
			{
				bullet.isHit = 0;
			}
			///当たり判定の距離 
			//弾が敵に当たった時の判定の処理
			//ダメージ判定
			
				if ((distance.x + distance.y <= ((enemy.radius / 2) + enemy.radius) * ((enemy.radius / 2) + enemy.radius) * 1))
				{
					{
						if (!enemy.isAlive) {
							enemy.Life -= 10;
						}
					}
						enemy.isAlive = true;
					
				} else {
					enemy.isAlive = false;
				}
			
			if (enemy.isAlive == true) {

			;

				enemy.timer -= 1;

				if (enemy.timer == 0) {
					enemy.timer = 5;
					enemy.isAlive = false;
				}
			}
			if (enemy.Life <= 0) {

				cuurrentScene = GAMECLEAR;
			} 
			
			//プレイヤーと敵がぶつかった時の処理
			//ダメージ判定
			if (distance1.x + distance1.y <= ((player.radius + enemy.radius) * (player.radius + enemy.radius)))
			{
				if (!player.isAlive1) {
					player.Life -= 1;
				}
				player.isAlive1 = false;

			} else {
				player.isAlive1 = true;
			}
			if (player.isAlive1 == false) {

				player.timer -= 1;
				if (player.timer == 0) {

					player.timer = 120;
					player.isAlive1 = true;

				}
			} else if (player.isAlive1 == true) {
				if (!player.isAlive1) {
					player.Life -= 0;
				}
			}
			if (player.Life == 0) {
				cuurrentScene = GAMEOVER;
			} 
			//音楽
			if(cuurrentScene == GAMECLEAR|| cuurrentScene == GAMEOVER){
			//Novice::StopAudio(bgmPlayHandle1);
			//} else if (!Novice::IsPlayingAudio(bgmPlayHandle1)) {
				//bgmPlayHandle1 = Novice::PlayAudio(audioHandle1, true, 0.5f);
			}

			break;

		case GAMECLEAR:

			if (keys[DIK_Q] == !preKeys[DIK_Q]) {
				cuurrentScene = TITLE;
			}
			if (keys[DIK_R] == !preKeys[DIK_R]) {
				cuurrentScene = PLAY;
				playScenePosY0 = 0;
				playScenePosY1 = -720;
				enemy.Life = 200;
				player.Life = 5;
				player.pos = { 320.0f ,680.0f };
				enemy.pos = { 210.0f,200.0f };
			} 
			
			break;

		case GAMEOVER:
			if (keys[DIK_Q] == !preKeys[DIK_Q]) {
				cuurrentScene = TITLE;
			}
			if (keys[DIK_R] == !preKeys[DIK_R]) {
				cuurrentScene = PLAY;
				playScenePosY0 = 0;
				playScenePosY1 = -720;
				enemy.Life = 300;
				player.Life = 5;
				player.pos = { 320.0f ,680.0f };
				enemy.pos = { 210.0f,200.0f };
			}
			break;
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///


		switch (cuurrentScene)
		{
		case TITLE:
			Novice::DrawSprite(0, 0, grapHandle17, 1, 1, 0.0f, WHITE);
			break;


		case PLAY:

			Novice::DrawSprite(0, playScenePosY0, grapHandle1, 1, 1, 0.0f, WHITE);
			Novice::DrawSprite(0, playScenePosY1, grapHandle2, 1, 1, 0.0f, WHITE);
			if (enemy.isAlive == false) {
				Novice::DrawSprite(static_cast<int>(enemy.pos.x) - 100, static_cast<int>(enemy.pos.y) - 100, static_cast<int>(grapHandle6), 0.75, 0.75, 0.0f, WHITE);
			} else if (enemy.isAlive == true && enemy.timer > 1) {
				Novice::DrawSprite(static_cast<int>(enemy.pos.x) - 100, static_cast<int>(enemy.pos.y) - 100, static_cast<int>(grapHandle), 0.75, 0.75, 0.0f, WHITE);
			}
			if (bullet.isHit == 1) {
				Novice::DrawSprite(static_cast<int>(bullet.pos.x) - 15, static_cast<int>(bullet.pos.y), static_cast<int>(grapHandle5), 1, 1, 0.0f, WHITE);
			} else if (bullet.isHit == 0) {

			}
			Novice::DrawBox(0, 0, 50, 720, 0.0f, 0x9badb7FF, kFillModeSolid);
			Novice::DrawBox(0, 0, 1280, 50, 0.0f, 0x9badb7FF, kFillModeSolid);
			Novice::DrawBox(0, 670, 1280, 50, 0.0f, 0x9badb7FF, kFillModeSolid);
			Novice::DrawBox(600, 0, 680, 720, 0.0f, 0x9badb7FF, kFillModeSolid);
			if (player.isAlive1 == true)
			{
				Novice::DrawSprite(static_cast<int>(player.pos.x), static_cast<int>(player.pos.y), static_cast<int>(grapHandle3), 1, 1, 0.0f, WHITE);
			} else if (player.isAlive1 == false && player.timer > 1)
			{
				Novice::DrawSprite(static_cast<int>(player.pos.x), static_cast<int>(player.pos.y), static_cast<int>(grapHandle4), 1, 1, 0.0f, WHITE);
			} else if (player.Life == 0 && player.timer > 120)
			{
				Novice::DrawSprite(static_cast<int>(player.pos.x) - 15, static_cast<int>(player.pos.y) - 15, static_cast<int>(grapHandle), 1, 1, 0.0f, WHITE);
			}
			//Novice::DrawSprite(1130, 540, static_cast<int>(grapHandle7), 3, 3, 0.0f, WHITE);
			//Novice::DrawSprite(1070, 600, static_cast<int>(grapHandle8), 3, 3, 0.0f, WHITE);
			//Novice::DrawSprite(1130, 600, static_cast<int>(grapHandle9), 3, 3, 0.0f, WHITE);
			//Novice::DrawSprite(1190, 600, static_cast<int>(grapHandle10), 3, 3, 0.0f, WHITE);
			//Novice::DrawSprite(910, 570, static_cast<int>(grapHandle11), 2, 2, 0.0f, WHITE);
			//Novice::DrawSprite(940, 570, static_cast<int>(grapHandle12), 2, 2, 0.0f, WHITE);
			//Novice::DrawSprite(970, 570, static_cast<int>(grapHandle13), 2, 2, 0.0f, WHITE);
			//Novice::DrawSprite(1000, 570, static_cast<int>(grapHandle14), 2, 2, 0.0f, WHITE);
			//Novice::DrawSprite(650, 570, static_cast<int>(grapHandle15), 2, 2, 0.0f, WHITE);
			//Novice::DrawSprite(850, 570, static_cast<int>(grapHandle16), 2, 2, 0.0f, WHITE);

			break;

		case GAMECLEAR:
			Novice::DrawSprite(0, 0, grapHandle18, 1, 1, 0.0f, WHITE);
			break;
		case GAMEOVER:
			Novice::DrawSprite(0, 0, grapHandle19, 1, 1, 0.0f, WHITE);
			break;
		}
		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
