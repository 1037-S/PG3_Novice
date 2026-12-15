#pragma once
#include <memory>

class IsScene;

class GameManager
{
public:
	GameManager();
	~GameManager();

	int Run();

private:
	// シーンを保持するメンバ変数
	std::unique_ptr<IsScene> sceneArr_[3];

	int currentSceneNo_; // 現在のシーン
	int prevSceneNo_; // 前回のシーン
};

