#include "Background.h"

void Background::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Background/moon/moon_sky.png");
	groundTex.Load("Asset/Textures/GameScene/Background/moon/moon_front.png");

	m_pos = { 0,0,0.0f };			//背景1枚目
	m_pos2 = { 1280.0f,0 };			//背景2枚目
	for (int i = 0; i < 2; ++i)
	{
		m_groundPos[i] = { i * 1280.0f,-200 };		//地面
	}

	//オブジェクトの種類は「背景」
	m_objType = ObjectType::Background;
}

void Background::Update()
{
	//スクロール
	m_pos.x -= 1.0f;
	if (m_pos.x <= -1280)
	{
		m_pos.x = 1280;
	}

	m_pos2.x -= 1.0f;
	if (m_pos2.x <= -1280)
	{
		m_pos2.x = 1280;
	}

	for (int i = 0; i < 2; ++i)
	{
		m_groundPos[i].x -= 1.0f;
		if (m_groundPos[i].x <= -1280)
		{
			m_groundPos[i].x = 1280;
		}
	}
}

void Background::Draw()
{
	//背景1,2枚目
	Math::Rectangle rc;
	rc = { 0,0,1900,1000 };
	
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_tex, m_pos.x, m_pos.y, 1280, 720, &rc);
	//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲

	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_tex, m_pos2.x, m_pos2.y, 1280, 720, &rc);
	//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲

	//地面
	Math::Rectangle rcGround;
	rcGround = { 0,0,3800,960 };

	//for (int i = 0; i < 2; ++i)
	//{
	//	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
	//		&groundTex, m_groundPos[i].x, m_groundPos[i].y, 1280, 360, &rcGround);
	//	//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	//}
}

void Background::Release()
{
}
