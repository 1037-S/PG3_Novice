#pragma once
enum Scene {
	TITLE,
	STAGE,
	CLEAR
};

class IsScene
{
public:
	
	virtual ~IsScene();

	virtual void Initalize() = 0;
	virtual void Update(char* keys, char* preKeys) = 0;
	virtual void Draw() = 0;

	int GetSceneNo() const { return SceneNo; }

protected:
	static int SceneNo;
};

