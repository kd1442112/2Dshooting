#include "BossBullet.h"
#include "../../Scene/GameScene/GameScene.h"
#include "../Player/Player.h"
#include "../../Object/Boss/Boss.h"

void BossBullet::Init()
{
	m_tex.Load("Asset/Textures/GameScene/Bullet/enemy_bullet.png");
	m_pos = {};
	m_aliveFlg = true;
	m_objType = ObjectType::BossBullet;		// 種類は「ボスの弾」
}

void BossBullet	::Update()
{
	if (!m_aliveFlg) return;

	m_pos.x += m_enemyBulletMove.x;
	m_pos.y += m_enemyBulletMove.y;

	// 画面外に出たら寿命切れ
	if (m_pos.x < -648)
	{
		m_aliveFlg = false;
	}

	//ボスの弾とプレイヤーの当たり判定
	for (auto& obj : m_owner->GetObjList())
	{
		//オブジェクトリストの中から「プレイヤー」とだけ当たり判定する
		if (obj->GetObjectType() == ObjectType::Player)
		{
			Player* player = dynamic_cast<Player*>(obj.get());

			if (m_pos.x > player->GetPos().x)
			{
				//追尾(ホーミング)
				//ベクトル計算で弾の移動方向を算出
				//目的地(プレイヤー座標)-現在地(ボスの座標)
				//Math::Vector3 bossBulletMove = player->GetPos() - m_pos;

				//bossBulletMove.Length();

				////ベクトルの正規化(長さを1にする)
				//bossBulletMove.Normalize();

				////ボスの弾を自機に向かって移動させる
				//m_pos += bossBulletMove * 1;
				//						  ↑スピード
			}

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
					obj->OnBossBulletPlayerHit();
					m_aliveFlg = false;
				}
			}
		}
	}
}

void BossBullet::Draw()
{
	if (!m_aliveFlg) return;

	Math::Rectangle rc = { 0,0,160,71 };

	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_tex, m_pos.x, m_pos.y, 24, 24, &rc);
}

void BossBullet::BossShotBullet(float _degree, float _speed)
{
	m_pos.x += m_enemyBulletMove.x;
	m_pos.y += m_enemyBulletMove.y;

	m_enemyBulletMove.x = cos(DirectX::XMConvertToRadians(_degree)) * _speed;
	m_enemyBulletMove.y = sin(DirectX::XMConvertToRadians(_degree)) * _speed;
}

void BossBullet::Release()
{

}