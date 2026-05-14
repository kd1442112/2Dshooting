#pragma once

//全てのゲーム内オブジェクトの基底クラス
class BaseObject
{
public:

	//オブジェクトの種類
	enum class ObjectType
	{
		None,		//タイプ無し
		Enemy,		//エネミー
		Boss,		//ボス
		Bullet,		//弾
		EnemyBullet,//敵の弾
		BossBullet, //ボスの弾
		Player,		//プレイヤー
		Score,		//スコア
		Background, //背景
	};

	BaseObject() {}
	virtual ~BaseObject() { Release(); }
	//基底クラスのデストラクタは絶対に仮想関数にする

	//派生先で挙動を変える(上書きする)関数は仮想関数に
	virtual void Update();
	virtual void Draw();
	virtual void Init();

	// Hit時の処理　※派生先で挙動を変える！
	virtual void OnBulletEnemyHit() {}
	virtual void OnPlayerEnemyHit() {}
	virtual void OnEnemyBulletPlayerHit() {}
	virtual void OnBulletBossHit() {}
	virtual void OnBossBulletPlayerHit() {}

	ObjectType GetObjectType() { return m_objType; }
	Math::Vector3 GetPos() { return m_pos; }
	bool GetAliveFlg() { return m_aliveFlg; }
	int GetHP() { return m_HP; }

	//このクラスと派生先のクラス内からのみアクセス可
protected:

	virtual void Release();

	KdTexture		m_tex;				//テクスチャ
	Math::Vector3	m_pos = {};			//座標
	bool			m_aliveFlg = true;	//生存フラグ
	int				m_HP = 0;			//HP

	//オブジェクトの種類
	ObjectType m_objType = ObjectType::None;
};