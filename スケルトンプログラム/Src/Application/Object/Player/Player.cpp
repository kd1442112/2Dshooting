#include "Player.h"
#include "../../Scene/GameScene/GameScene.h"
#include "../Bullet/Bullet.h"
#include "../Enemy/Enemy.h"
#include "../Boss/Boss.h"

void Player::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Player/sprite_player_spaceship_up_down.png");
	m_pos = { -550,0,0 };			//初期化
	m_aliveFlg = true;

	m_boostTex.Load("Asset/Textures/GameScene/Player/sprite_player_spaceship_exhaust_high.png");
	m_boostPos = { m_pos.x - 32, m_pos.y,0 };

	m_explosionTex.Load("Asset/Textures/GameScene/Enemy/explosion-sheet.png");

	m_HP = 5;
	m_playerHPTex[5].Load("Asset/Textures/GameScene/Player/HP.png");
	for (int i = 0; i < 5; ++i)
	{
		m_playerHPTex[i].Load("Asset/Textures/GameScene/Player/sprite_player_spaceship_up_down.png");
	}

	//オブジェクトの種類は「プレイヤー」
	m_objType = ObjectType::Player;
}

void Player::Update()
{
	//if (!m_aliveFlg) return;

	//画面端判定
	if (m_pos.x <= -628 + 32)
	{
		m_pos.x = -628 + 32;
	}
	if (m_pos.x >= 640 - 32)
	{
		m_pos.x = 640 - 32;
	}
	if (m_pos.y <= -360 + 32)
	{
		m_pos.y = -360 + 32;
	}
	if (m_pos.y >= 360 - 32)
	{
		m_pos.y = 360 - 32;
	}

	//弾発射待機時間管理
	shotWait--;
	if (shotWait <= 0)
	{
		shotWait = 0;
	}

	//HPチェック
	if (m_HP <= 0)
	{
		m_aliveFlg = false;
	}

	//プレイヤー操作
	if (m_aliveFlg) 
	{
		//移動
		float moveSpd = 5.0f;
		Math::Vector3 moveVec = Math::Vector3::Zero;

		if (GetAsyncKeyState(VK_LEFT) & 0x8000)
		{
			moveVec.x = -1.0f;
		}
		if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
		{
			moveVec.x = 1.0f;
		}
		if (GetAsyncKeyState(VK_UP) & 0x8000)
		{
			moveVec.y = 1.0f;
		}
		if (GetAsyncKeyState(VK_DOWN) & 0x8000)
		{
			moveVec.y = -1.0f;
		}
		moveVec.Normalize();
		m_pos += moveVec * moveSpd;

		//スペースキーで弾発射
		if (GetAsyncKeyState(VK_SPACE) & 0x8000)
		{
			if (shotWait == 0)
			{
				// 弾１個分のインスタンスを生成 & 初期化してリストへ追加
				std::shared_ptr<Bullet> bullet;
				bullet = std::make_shared<Bullet>();	// ①生成
				bullet->Init();							// ②初期化
				bullet->SetOwner(m_owner);              // 所有者はシーン（m_owner）を渡す
				bullet->SetPos(m_pos);
				bullet->PlayerShotBullet(0, 10);
				m_owner->AddObject(bullet);				//③リストへ追加
				shotWait = 10.0f;
			}
		}

		if (GetAsyncKeyState('Z') & 0x8000)
		{
			if (shotWait == 0)
			{
				for (int i = 0; i < 3; ++i)
				{
					// 弾１個分のインスタンスを生成 & 初期化してリストへ追加
					std::shared_ptr<Bullet> bullet;
					bullet = std::make_shared<Bullet>();	// ①生成
					bullet->Init();							// ②初期化
					bullet->SetOwner(m_owner);              // 所有者はシーン（m_owner）を渡す
					bullet->SetPos(m_pos);
					bullet->PlayerShotBullet(-20 + (i * 20), 10);
					m_owner->AddObject(bullet);				//③リストへ追加
					shotWait = 30.0f;
				}
			}
		}

		//回復デバッグキー
		if (GetAsyncKeyState('H') & 0x8000)
		{
			m_HP = 5;
		}
	}	

	//プレイヤーと敵の当たり判定
	for (auto& obj : m_owner->GetObjList())
	{
		//オブジェクトリストの中から「敵」とだけ当たり判定する
		if (obj->GetObjectType() == ObjectType::Enemy)
		{
			Enemy* enemy = dynamic_cast<Enemy*>(obj.get());

			//プレイヤーまたは敵の生存フラグがOFFなら当たり判定しない
			if (!m_aliveFlg || !enemy->GetAliveFlg()) continue;

			//対象の座標（ベクトル） - 自分の座標（ベクトル）
			// = 対象へのベクトル（矢印）
			Math::Vector3 v;
			v = obj->GetPos() - m_pos;

			//球判定...ベクトルの長さで判定
			if (v.Length() < 60.0f)
			{
				//Hit時の処理を行う
				obj->OnPlayerEnemyHit();

				if (!m_invFlg)
				{
					//爆発
					m_explosionFlg = true;

					//HP処理
					m_HP -= 1;

					m_invFlg = true;
					m_invTime = 120.0f;
				}
			}
		}

		//オブジェクトリストの中から「ボス」とだけ当たり判定する
		if (obj->GetObjectType() == ObjectType::Boss)
		{
			Boss* boss = dynamic_cast<Boss*>(obj.get());

			//プレイヤーまたはボスの生存フラグがOFFなら当たり判定しない
			if (!m_aliveFlg || !boss->GetAliveFlg()) continue;

			//対象の座標（ベクトル） - 自分の座標（ベクトル）
			// = 対象へのベクトル（矢印）
			Math::Vector3 vBoss;
			vBoss = obj->GetPos() - m_pos;

			//球判定...ベクトルの長さで判定
			if (vBoss.Length() < 60.0f)
			{
				//Hit時の処理を行う
				obj->OnPlayerEnemyHit();

				if (!m_invFlg)
				{
					//爆発
					m_explosionFlg = true;

					//HP処理
					m_HP -= 1;

					m_invFlg = true;
					m_invTime = 120.0f;
				}
			}
		}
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

	//無敵時間を減らす処理
	if (m_invFlg)
	{
		m_invTime--;
		//無敵時間が0より小さくなれば無敵Flgをfalseにする
		if (m_invTime <= 0)
		{
			m_invTime = 0;
			m_invFlg = false;
			m_alpha = 1.0f;
		}

		//アルファ値を0.5と1を往復させる
		m_alpha += m_delta;

		//アルファ値が0.5より小さければデルタ値を0.1増やす
		if (m_alpha <= 0.5)
		{ 
			m_delta = +0.1f;
		}

		//アルファ値が1より大きければデルタ値を0.1減らす
		else if (m_alpha >= 1) 
		{ 
			m_delta = -0.1f;
		}
	}

	//アニメーション処理
	m_anime += 0.2;
	if (m_anime >= 2)
	{
		m_anime = 0;
	}
	m_boostPos = { m_pos.x - 32, m_pos.y, 0 };
}

void Player::Draw()
{
	if (m_aliveFlg)
	{
		//プレイヤー
		Math::Rectangle rc = { 2100,0,350,150 };
		Math::Color color = { 1,1,1,m_alpha };
		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_tex, m_pos.x, m_pos.y, 64, 64, &rc, &color);
		//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲

		//アニメーション
		int boostAnime[2] = { 0,64 };
		Math::Rectangle rcBoost = { boostAnime[(int)m_anime],0,64,32 };
		KdShaderManager::GetInstance().m_spriteShader.DrawTex(&m_boostTex, m_boostPos.x, m_boostPos.y, 24, 12, &rcBoost);
	}

	//爆発
	if (m_explosionFlg)
	{
		int explosionAnime[7] = { 0, 400, 800, 1200, 1600, 2000, 2400 };
		Math::Rectangle rcExplosion = { explosionAnime[(int)m_explosionAnime],0, 400, 300 };

		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_explosionTex, m_pos.x, m_pos.y, 96, 96, &rcExplosion);
		//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	}

	//体力
	Math::Rectangle rcHP = { 2100,0,350,150 };
	
	for (int i = 0; i < m_HP; ++i)
	{
		Math::Rectangle rcHP = { 2100,0,350,150 };
		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_playerHPTex[i], -600 + (i * 32), 320, 32, 32, &rcHP);
		//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
	}

	Math::Rectangle rcHPFont = { 4,4,42,42 };
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_playerHPTex[2], -600, 310, 50, 50, &rcHPFont);
	//テクスチャ、x座標、y座標、幅、高さ、切り取り範囲
}

void Player::OnEnemyBulletPlayerHit()
{
	//爆発
	m_explosionFlg = true;

	if (!m_invFlg)
	{
		//HP処理
		m_HP -= 1;

		m_invFlg = true;
		m_invTime = 120.0f;
	}
}

void Player::OnBossBulletPlayerHit()
{
	//爆発
	m_explosionFlg = true;

	if (!m_invFlg)
	{
		//HP処理
		m_HP -= 1;

		m_invFlg = true;
		m_invTime = 120.0f;
	}
}

void Player::PlayerShotBullet(float _degree, float _speed)
{

}

void Player::Release()
{
	//テクスチャはKdTexture型のデストラクタで
	//自動ReleaseされるのでReleaseを呼ぶ必要無し
}
