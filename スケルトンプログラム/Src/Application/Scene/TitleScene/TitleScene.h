#pragma once

#include "../BaseScene/BaseScene.h"

class TitleScene :public BaseScene
{
public:

	TitleScene() { Init(); }
	~TitleScene() {}

	void Init() override;
	void Update() override;
	void Draw() override;
	void Release() override;

private:

	void PreSceneChange() override;

	KdTexture startTex;
	KdTexture titleTex;
	KdTexture m_playerTex;

	Math::Vector2 m_backPos[2];
	Math::Vector2 m_titlePos;
	Math::Vector2 m_startPos;
	Math::Vector2 m_playerPos = { -680, 0 };

	float m_alpha;
	float m_alphaAdd;
};