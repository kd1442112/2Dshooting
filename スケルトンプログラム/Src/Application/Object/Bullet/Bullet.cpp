#include "Bullet.h"
#include "../../Scene/GameScene/GameScene.h"
#include "../Enemy/Enemy.h"
#include "../Boss/Boss.h"

void Bullet::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Bullet/bullet.png");
	m_pos = {};
	m_aliveFlg = true;
	m_objType = ObjectType::Bullet;		// 種類は「弾」
}

void Bullet::Update()
{
	if (!m_aliveFlg) return;

	m_pos.x += m_playerBulletMove.x;
	m_pos.y += m_playerBulletMove.y;

	// 画面外に出たら寿命切れ
	if (m_pos.x > 648)
	{
		m_aliveFlg = false;
	}
	if (m_pos.y > 380 || m_pos.y < -380)
	{
		m_aliveFlg = false;
	}

	//弾と敵の当たり判定
	for (auto& obj : m_owner->GetObjList())
	{
		//オブジェクトリストの中から「敵」とだけ当たり判定する
		if (obj->GetObjectType() == ObjectType::Enemy)
		{
			Enemy* enemy = dynamic_cast<Enemy*>(obj.get());
			//if (Enemy* enemy = dynamic_cast<Enemy*>(obj.get()))

			//敵の生存フラグがOFFなら当たり判定しない
			if (!enemy->GetAliveFlg()) continue;
			else
			{
				//対象の座標（ベクトル） - 自分の座標（ベクトル）
				// = 対象へのベクトル（矢印）
				Math::Vector3 v;
				v = obj->GetPos() - m_pos;
					
				//球判定...ベクトルの長さで判定
				if (v.Length() < 32.0f)
				{
					//Hit時の処理を行う
					obj->OnBulletEnemyHit();
					m_aliveFlg = false;
				}
			}
		}

		//オブジェクトリストの中から「ボス」とだけ当たり判定する
		if (obj->GetObjectType() == ObjectType::Boss)
		{
			Boss* boss = dynamic_cast<Boss*>(obj.get());

			//ボスの生存フラグがOFFなら当たり判定しない
			if (!boss->GetAliveFlg()) continue;
			else
			{
				//対象の座標（ベクトル） - 自分の座標（ベクトル）
				// = 対象へのベクトル（矢印）
				Math::Vector3 vBoss;
				vBoss = obj->GetPos() - m_pos;

				//球判定...ベクトルの長さで判定
				if (vBoss.Length() < 60.0f)
				{
					//Hit時の処理を行う
					obj->OnBulletBossHit();
					m_aliveFlg = false;
				}
			}
		}
	}
}

void Bullet::Draw()
{
	if (m_aliveFlg)
	{
		Math::Rectangle rc = { 0,0,160,71 };
		KdShaderManager::GetInstance().m_spriteShader.DrawTex(
			&m_tex, m_pos.x, m_pos.y, 16, 16, &rc);
	}
}

void Bullet::PlayerShotBullet(float _degree, float _speed)
{
	m_pos.x += m_playerBulletMove.x;
	m_pos.y += m_playerBulletMove.y;

	m_playerBulletMove.x = cos(DirectX::XMConvertToRadians(_degree)) * _speed;
	m_playerBulletMove.y = sin(DirectX::XMConvertToRadians(_degree)) * _speed;
}

void Bullet::Release()
{
}