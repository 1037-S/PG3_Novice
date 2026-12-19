#pragma once
class Player
{
public:
	struct Vector2
	{
		float x;
		float y;
	};

	Player();

	void Initialize();
	void Update();
	void Draw();

	void MoveRight();
	void MoveLeft();

private:
	Vector2 pos_={0.0f,0.0f};
	int radius_;
	float speed_ = 5.0f;
};

