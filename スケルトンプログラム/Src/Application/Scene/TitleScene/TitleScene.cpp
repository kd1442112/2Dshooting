#include "TitleScene.h"

#include "../SceneManager.h"

void TitleScene::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Background/moon/moon_sky.png");
	startTex.Load("Asset/Textures/TitleScene/start.png");
	titleTex.Load("Asset/Textures/TitleScene/title.png");
	m_playerTex.Load("Asset/Textures/GameScene/Player/sprite_player_spaceship_up_down.png");
	m_alpha = 1;
	m_alphaAdd = -0.01f;
	for (int i = 0; i < 2; ++i)
	{
		m_backPos[i] = { i * 1280.0f,0 };		//背景1,2枚目
	}
	m_titlePos = { 0,270 };
	m_startPos = { 0,-200 };
}

void TitleScene::Update()
{
	m_prevSceneChangeTime--;
	if (m_prevSceneChangeTime <= 0)
	{
		m_prevSceneChangeTime = 0;
	}

	for (int i = 0; i < 2; ++i)
	{
		m_backPos[i].x -= 1.0f;
		if (m_backPos[i].x <= -1280)
		{
			m_backPos[i].x = 1280;
		}
	}

	m_playerPos.x += 2.0f;
	if (m_playerPos.x >= 680)
	{
		m_playerPos.x = -680;
	}

	//点滅
	m_alpha += m_alphaAdd;

	if (m_alpha > 1.0f) {
		m_alphaAdd *= -1;
	}
	if (m_alpha < 0.3f) {
		m_alphaAdd *= -1;
	}

	if (m_sceneChangeTimeFlg)
	{
		m_nextSceneChangeTime++;
		if (m_nextSceneChangeTime >= 30)
		{
			SceneManager::Instance().SetNextScene(SceneManager::SceneType::Game);
			m_nextSceneChangeTime = 30;
		}
	}

	if (GetAsyncKeyState(VK_RETURN) & 0x8000)
	{
		PreSceneChange();
	}
}

void TitleScene::Draw()
{
	//背景1,2枚目
	for (int i = 0; i < 2; ++i)
	{
		Math::Rectangle rc;
		rc = { 0,0,1900,1000 };
		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_tex, m_backPos[i].x, m_backPos[i].y, 1280, 720, &rc);
	}

	Math::Rectangle rcTitle = { 0,0,498,104 };
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(&titleTex, m_titlePos.x, m_titlePos.y, 498, 154, &rcTitle);

	Math::Color color = { 1,1,1,m_alpha };
	Math::Rectangle rcStart = { 0,0,267,67 };
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(&startTex, m_startPos.x, m_startPos.y, 267, 67, &rcStart, &color);

	//プレイヤー
	Math::Rectangle rcPlayer = { 2100,0,350,150 };
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_playerTex, m_playerPos.x, m_playerPos.y, 64, 64, &rcPlayer);
	//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	
	Math::Color prevSceneColor = { 0,0,0, m_prevSceneChangeTime / 30.0f };
	SHADER.m_spriteShader.DrawBox(0, 0, 1280, 720, &prevSceneColor, true);
	
	if(m_sceneChangeTimeFlg)
	{
		Math::Color nextSceneColor = { 0,0,0, m_nextSceneChangeTime / 30.0f };
		SHADER.m_spriteShader.DrawBox(0, 0, 1280, 720, &nextSceneColor, true);
	}
}

void TitleScene::PreSceneChange()
{
	m_sceneChangeTimeFlg = true;
}

void TitleScene::Release()
{

}
