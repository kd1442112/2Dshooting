#pragma once

#include "../BaseObject.h"

class GameScene;
class Boss;

class BossBullet : public BaseObject
{
public:

	BossBullet() {}
	~BossBullet() { Release(); }

	void Update() override;
	void Draw()   override;
	void Init()   override;

	void SetPos(Math::Vector3 _pos) { m_pos = _pos; }

	//シーン情報をセット
	void SetOwner(GameScene* _owner) { m_owner = _owner; }

	void BossShotBullet(float _degree, float _speed);

private:

	void Release() override;

	GameScene* m_owner = nullptr;

	//ボスの弾の移動量
	Math::Vector2 m_enemyBulletMove = {};
};