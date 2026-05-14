#include "Boss.h"
#include "../../Scene/GameScene/GameScene.h"
#include "../Bullet/BossBullet.h"

void Boss::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Enemy/enemytower.png");
	m_explosionTex.Load("Asset/Textures/GameScene/Enemy/explosion-sheet.png");

	m_pos = { 3300.0f,0,0.0f };			//初期化
	m_aliveFlg = true;

	m_HP = 25;

	//オブジェクトの種類は「ボス」
	m_objType = ObjectType::Boss;
}

void Boss::Update()
{
	//HPチェック
	if (m_HP <= 0)
	{
		m_aliveFlg = false;
	}

	//デバッグ
	if (GetAsyncKeyState('B') & 0x8000)
	{
		m_aliveFlg = false;
	}

	//座標
	m_pos.x -= 2.0f;
	if (m_pos.x <= 590)
	{
		m_pos.x = 590;

		//1%の確率で敵の弾発射(オブジェクト生成後リストに追加)
		if (shotWait == 0)
		{
			if (m_aliveFlg)
			{
				if (rand() % 100 < 50)
				{
					for (int i = 0; i < 7; ++i)
					{
						//敵の弾１個分のインスタンスを生成 & 初期化してリストへ追加
						std::shared_ptr<BossBullet> bossBullet;
						bossBullet = std::make_shared<BossBullet>();	// ①生成
						bossBullet->Init();							// ②初期化
						bossBullet->SetOwner(m_owner);              // 所有者はシーン（m_owner）を渡す
						bossBullet->SetPos(m_pos);
						bossBullet->BossShotBullet(-20 + (i * 8), -3.5f);
						m_owner->AddObject(bossBullet);				//③リストへ追加
						shotWait = 130.0f;
					}
				}
				else
				{
					for (int i = 0; i < 5; ++i)
					{
						//敵の弾１個分のインスタンスを生成 & 初期化してリストへ追加
						std::shared_ptr<BossBullet> bossBullet;
						bossBullet = std::make_shared<BossBullet>();	// ①生成
						bossBullet->Init();							// ②初期化
						bossBullet->SetOwner(m_owner);              // 所有者はシーン（m_owner）を渡す
						bossBullet->SetPos(m_pos);
						bossBullet->BossShotBullet(-20 + (i * 12), -3.5f);
						m_owner->AddObject(bossBullet);				//③リストへ追加
						shotWait = 90.0f;
					}
				}
			}
		}
	}

	m_pos.y += m_move.y;

	if (m_pos.y <= -300 || m_pos.y >= 300)
	{
		m_move.y *= -1.0f;
	}

	//弾発射待機時間管理
	shotWait--;
	if (shotWait <= 0)
	{
		shotWait = 0;
	}

	//アニメーション処理

	//爆発
	if (m_explosionFlg)
	{
		m_explosionAnime += 0.2;
		if (m_explosionAnime >= 7)
		{
			m_explosionAnime = 0;
			m_explosionFlg = false;
		}
	}
}

void Boss::Draw()
{
	if (m_aliveFlg)
	{
		Math::Rectangle rc = { 0, 0, 155, 240 };

		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_tex, m_pos.x, m_pos.y, 128, 128, &rc);
		//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	}

	if (m_explosionFlg)
	{
		int explosionAnime[7] = { 0, 400, 800, 1200, 1600, 2000, 2400 };
		Math::Rectangle rcExplosion = { explosionAnime[(int)m_explosionAnime],0, 400, 300 };

		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_explosionTex, m_pos.x, m_pos.y, 96, 96, &rcExplosion);
		//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	}
}

void Boss::OnBulletBossHit()
{
	//爆発
	m_explosionFlg = true;

	m_HP--;
}

void Boss::Release()
{

}
