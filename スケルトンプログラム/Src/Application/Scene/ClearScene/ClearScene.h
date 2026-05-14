#pragma once

#include "../BaseScene/BaseScene.h"

class ClearScene :public BaseScene {

public:

	ClearScene() { Init(); }
	~ClearScene() {}

	void Init()			override;
	void Update()		override;
	void Draw()			override;
	void Release()		override;

private:

	void PreSceneChange() override;

	KdTexture m_tex;
	KdTexture m_resultTex;
	KdTexture m_clearTex;
	KdTexture m_retryTex;
	KdTexture m_enterTex;

	Math::Vector2 m_backPos[2];

	float m_nextTitleSceneChangeTime = 0;
	bool m_titleSceneChangeTimeFlg = false;
};