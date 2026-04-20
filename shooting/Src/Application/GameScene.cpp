#include "GameScene.h"
#include"Scene.h"

void GameScene::Update()
{
}

void GameScene::Draw()
{
	Player* player = m_owner->GetPlayer();

	// •¶š—ñ•\¦
	SHADER.m_spriteShader.DrawString(0, 0, "ƒQ[ƒ€‰æ–Ê", Math::Vector4(1, 1, 0, 1));
}
