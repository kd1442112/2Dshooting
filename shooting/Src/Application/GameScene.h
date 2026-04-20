#pragma once
#include "State.h"

class Scene;

class GameScene :public State {

public:

	GameScene() {}
	~GameScene() {}

	void Update()override;
	void Draw()override;

	void SetOwner(Scene* owner) { m_owner = owner; }

	Scene* m_owner;
};