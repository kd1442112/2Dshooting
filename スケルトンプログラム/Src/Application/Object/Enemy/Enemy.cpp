#include "Enemy.h"
#include "../../Scene/GameScene/GameScene.h"
#include "../Bullet/EnemyBullet.h"
#include "../Score/Score.h"

void Enemy::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Enemy/enemy_zig_zag-sheet.png");
	m_explosionTex.Load("Asset/Textures/GameScene/Enemy/explosion-sheet.png");

	//-300～300の範囲でランダムな値を生成
	 
	float y = (rand() % 601) - 300;

	m_pos = { 700.0f,y,0.0f };			//初期化
	m_aliveFlg = true;

	//オブジェクトの種類は「エネミー」
	m_objType = ObjectType::Enemy;
}

void Enemy::Update()
{
	m_pos.x -= 2.0f;
	if (m_pos.x <= -672)
	{
		m_pos.x = 672;
	}

	//弾発射待機時間管理
	shotWait--;
	if (shotWait <= 0)
	{
		shotWait = 0;
	}

	//1%の確率で敵の弾発射(オブジェクト生成後リストに追加)
	if (shotWait == 0)
	{
		if (m_aliveFlg)
		{

			if (m_pos.x <= 600)
			{
				if (rand() % 100 < 1)
				{
					for (int i = 0; i < 2; ++i)
					{
						//敵の弾１個分のインスタンスを生成 & 初期化してリストへ追加
						std::shared_ptr<EnemyBullet> enemyBullet;
						enemyBullet = std::make_shared<EnemyBullet>();	// ①生成
						enemyBullet->Init();							// ②初期化
						enemyBullet->SetOwner(m_owner);              // 所有者はシーン（m_owner）を渡す
						enemyBullet->SetPos(m_pos);
						enemyBullet->EnemyShotBullet(-20 + (i * 40), -3.5f);
						m_owner->AddObject(enemyBullet);				//③リストへ追加
					}
					shotWait = 160.0f;
				}
			}
		}
	}
	
	//アニメーション処理
	//敵
	m_boostAnime += 0.2;
	if (m_boostAnime >= 4)
	{
		m_boostAnime = 0;
	}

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

void Enemy::Draw()
{
	if (m_explosionFlg)
	{
		int explosionAnime[7] = { 0, 400, 800, 1200, 1600, 2000, 2400 };
		Math::Rectangle rcExplosion = { explosionAnime[(int)m_explosionAnime],0, 400, 300 };

		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_explosionTex, m_pos.x, m_pos.y, 96, 96, &rcExplosion);
		//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	}

	if (m_aliveFlg)
	{
		int boostAnime[4] = { 0, 362, 724, 1086 };
		Math::Rectangle rc = { boostAnime[(int)m_boostAnime], 0, 362, 214 };

		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_tex, m_pos.x, m_pos.y, 64, 64, &rc);
		//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	}
}

void Enemy::OnBulletEnemyHit()
{	
	//Hit時は生存フラグをOFF(ゲーム画面上から消滅)
	m_aliveFlg = false;
	
	//爆発
	m_explosionFlg = true;


}

void Enemy::OnPlayerEnemyHit()
{
	//Hit時は生存フラグをOFF(ゲーム画面上から消滅)
	m_aliveFlg = false;
	
	//爆発
	m_explosionFlg = true;
}

void Enemy::Release()
{

}