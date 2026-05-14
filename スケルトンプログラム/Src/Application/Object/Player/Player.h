#pragma once

//基本的にヘッダーファイルの中で
//別のヘッダーファイルをインクルードしてはいけない
//継承元クラスのヘッダーのみインクルードが必須なので可
#include "../BaseObject.h"

class GameScene;

class Player :public BaseObject
{
public:

	Player() {}
	~Player() override { Release(); }

	//基底クラスの仮想関数をオーバーライド
	//override指定子は無くてもオーバーライドはされるが
	//overrideしているかどうかを判別する目的でつけるべき (可読性の問題もある)
	void Update()	override;
	void Draw()		override;
	void Init()		override;

	//シーン情報をセット
	void SetOwner(GameScene* _owner) { m_owner = _owner; }

	void PlayerShotBullet(float _degree, float _speed);

private:

	void OnEnemyBulletPlayerHit() override;
	void OnBossBulletPlayerHit() override;
	void Release()  override;

	GameScene* m_owner = nullptr;

	//弾発射待機時間管理
	float shotWait = 0;

	//アニメーション用
	Math::Vector3 m_boostPos;
	KdTexture m_boostTex;
	float m_anime = 0;

	//爆発アニメーション用
	KdTexture m_explosionTex;
	float m_explosionAnime = 0;
	bool m_explosionFlg = false;

	//HP管理用
	KdTexture m_playerHPTex[6];

	//点滅用
	float m_alpha = 1.0f;
	float m_delta = -0.1f;
	float m_invTime = 0.0f;		//無敵時間
	bool m_invFlg = false;		//無敵フラグ
	
};