#include "TitleScene.h"

void TitleScene::Update()
{
}

void TitleScene::Draw()
{
	// 文字列表示
	SHADER.m_spriteShader.DrawString(0, 0, "タイトル画面", Math::Vector4(1, 1, 0, 1));
}
