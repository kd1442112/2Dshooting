#include "EnemyBullet.h"
#include "../../Scene/GameScene/GameScene.h"
#include "../Player/Player.h"
#include "../../Object/Enemy/Enemy.h"

void EnemyBullet::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Bullet/enemy_bullet.png");
	m_pos = {};
	m_aliveFlg = true;
	m_objType = ObjectType::EnemyBullet;		// 種類は「敵の弾」
}

void EnemyBullet::Update()
{
	if (!m_aliveFlg) return;

	m_pos.x += m_enemyBulletMove.x;
	m_pos.y += m_enemyBulletMove.y;

	// 画面外に出たら寿命切れ
	if (m_pos.x < -648)
	{
		m_aliveFlg = false;
	}

	//敵の弾とプレイヤーの当たり判定
	for (auto& obj : m_owner->GetObjList())
	{
		//オブジェクトリストの中から「プレイヤー」とだけ当たり判定する
		if (obj->GetObjectType() == ObjectType::Player)
		{
			Player* player = dynamic_cast<Player*>(obj.get());

			//if (m_pos.x >= 0)
			//{
			//	
			//	//追尾(ホーミング)
			//	//ベクトル計算で弾の移動方向を算出
			//	//目的地(プレイヤー座標)-現在地(敵の座標)
			//	Math::Vector3 enemyBulletMove = player->GetPos() - m_pos;

			//	enemyBulletMove.Length();

			//	//ベクトルの正規化(長さを1にする)
			//	enemyBulletMove.Normalize();

			//	//敵を自機に向かって移動させる
			//	m_pos += enemyBulletMove * 1;
			//	//						  ↑スピード
			//}
			
			//プレイヤーの生存フラグがOFFなら当たり判定しない
			if (!player->GetAliveFlg()) continue;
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
					obj->OnEnemyBulletPlayerHit();
					m_aliveFlg = false;
				}
			}
		}
	}
}

void EnemyBullet::Draw()
{
	if (!m_aliveFlg) return;

	Math::Rectangle rc = { 0,0,160,71 };

	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_tex, m_pos.x, m_pos.y, 16, 16, &rc);
}

void EnemyBullet::EnemyShotBullet(float _degree, float _speed)
{
	m_pos.x += m_enemyBulletMove.x;
	m_pos.y += m_enemyBulletMove.y;

	m_enemyBulletMove.x = cos(DirectX::XMConvertToRadians(_degree)) * _speed;
	m_enemyBulletMove.y = sin(DirectX::XMConvertToRadians(_degree)) * _speed;
}

void EnemyBullet::Release()
{
}