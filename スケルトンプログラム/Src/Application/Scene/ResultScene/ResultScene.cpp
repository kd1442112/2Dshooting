#include "ResultScene.h"

#include "../SceneManager.h"

void ResultScene::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Background/moon/moon_sky.png");
	m_resultTex.Load("Asset/Textures/ResultScene/game_over.png");
	m_retryTex.Load("Asset/Textures/ResultScene/retry.png");
	m_enterTex.Load("Asset/Textures/ResultScene/enter_title.png");
	for (int i = 0; i < 2; ++i)
	{
		m_backPos[i] = { i * 1280.0f,0 };		//背景1,2枚目
	}
}

void ResultScene::Update()
{
	for (int i = 0; i < 2; ++i)
	{
		m_backPos[i].x -= 1.0f;
		if (m_backPos[i].x <= -1280)
		{
			m_backPos[i].x = 1280;
		}
	}

	m_prevSceneChangeTime--;
	if (m_prevSceneChangeTime <= 0)
	{
		m_prevSceneChangeTime = 0;
	}

	if (m_sceneChangeTimeFlg)
	{
		m_nextSceneChangeTime++;
		if (m_nextSceneChangeTime >= 30)
		{
			SceneManager::Instance().SetNextScene(SceneManager::SceneType::Title);
			m_nextSceneChangeTime = 30;
		}
	}

	if (GetAsyncKeyState(VK_RETURN) & 0x8000)
	{
		PreSceneChange();
	}

	if (GetAsyncKeyState('T') & 0x8000)
	{
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Title);
	}

	//リトライ
	if (GetAsyncKeyState('R') & 0x8000)
	{
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Game);
	}
}

void ResultScene::Draw()
{
	//背景1,2枚目
	for (int i = 0; i < 2; ++i)
	{
		Math::Rectangle rc;
		rc = { 0,0,1900,1000 };
		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_tex, m_backPos[i].x, m_backPos[i].y, 1280, 720, &rc);
	}

	Math::Rectangle rcResult = { 0,0,401,88 };
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(&m_resultTex, 0, 270, 401*1.2f, 88*1.2f, &rcResult);

	Math::Rectangle rcRetry = { 0,0,339,104 };
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(&m_retryTex, 0, -200, 339, 104, &rcRetry);

	Math::Rectangle rcEnter = { 0,0,460,104 };
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(&m_enterTex, 0, -300, 460, 104, &rcEnter);

	Math::Color prevSceneColor = { 0,0,0, m_prevSceneChangeTime / 30.0f };
	SHADER.m_spriteShader.DrawBox(0, 0, 1280, 720, &prevSceneColor, true);

	if (m_sceneChangeTimeFlg)
	{
		Math::Color nextSceneColor = { 0,0,0, m_nextSceneChangeTime / 30.0f };
		SHADER.m_spriteShader.DrawBox(0, 0, 1280, 720, &nextSceneColor, true);
	}
}

void ResultScene::PreSceneChange()
{
	m_sceneChangeTimeFlg = true;
}

void ResultScene::Release()
{
}
