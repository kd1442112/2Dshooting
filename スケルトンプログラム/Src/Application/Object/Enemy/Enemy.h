#pragma once

//基本的にヘッダーファイルの中で
//別のヘッダーファイルをインクルードしてはいけない
//継承元クラスのヘッダーのみインクルードが必須なので可
#include "../BaseObject.h"

class GameScene;
class EnemyBullet;

class Enemy :public BaseObject
{
public:

	Enemy() {}
	~Enemy() override { Release(); }

	//基底クラスの仮想関数をオーバーライド
	//override指定子は無くてもオーバーライドはされるが
	//overrideしているかどうかを判別する目的でつけるべき (可読性の問題もある)
	void Update()	override;
	void Draw()		override;
	void Init()		override;

	//シーン情報をセット
	void SetOwner(GameScene* _owner) { m_owner = _owner; }

private:

	//Hit時の処理をオーバーライド
	void OnBulletEnemyHit()	override;
	void OnPlayerEnemyHit()	override;
	void Release()  override;

	GameScene* m_owner = nullptr;

	//敵攻撃フラグ
	bool m_attackFlg = false;

	//敵の弾発射待機時間管理
	float shotWait = 0;

	//敵アニメーション用
	float m_boostAnime = 0;

	//敵爆発アニメーション用
	KdTexture m_explosionTex;
	float m_explosionAnime = 0;
	bool m_explosionFlg = false;

	int m_score = 0;
};