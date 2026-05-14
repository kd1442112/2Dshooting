#pragma once

#include "../BaseObject.h"

class GameScene;
class Player;

class Bullet : public BaseObject
{
public:

	Bullet() {}
	~Bullet() { Release(); }

	void Update() override;
	void Draw()   override;
	void Init()   override;

	void SetPos(Math::Vector3 _pos) { m_pos = _pos; }

	//シーン情報をセット
	void SetOwner(GameScene* _owner) { m_owner = _owner; }

	void PlayerShotBullet(float _degree, float _speed);

private:

	void Release() override;

	GameScene* m_owner = nullptr;

	//プレイヤーの弾の移動量
	Math::Vector2 m_playerBulletMove = {10,0};

	Math::Vector3 m_pos;			//座標

	
};