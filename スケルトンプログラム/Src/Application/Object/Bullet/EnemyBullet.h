#pragma once

#include "../BaseObject.h"

class GameScene;
class Enemy;

class EnemyBullet : public BaseObject
{
public:

	EnemyBullet() {}
	~EnemyBullet() { Release(); }

	void Update() override;
	void Draw()   override;
	void Init()   override;

	void SetPos(Math::Vector3 _pos) { m_pos = _pos; }

	//シーン情報をセット
	void SetOwner(GameScene* _owner) { m_owner = _owner; }

	void EnemyShotBullet(float _degree, float _speed);

private:

	void Release() override;

	GameScene* m_owner = nullptr;

	//敵の弾の移動量
	Math::Vector2 m_enemyBulletMove = {};

	//敵の弾の数
	int m_enemyBulletNum = 3;
};