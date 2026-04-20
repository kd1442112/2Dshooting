#pragma once

class Scene;	//前方宣言

class Player
{
public:

	Player() {}
	~Player() {}

	void Init();
	void Update();
	void Draw();
	void Action();

	void SetTex(KdTexture* tex) { m_tex = tex; }
	void SetOwner(Scene* owner) { m_owner = owner; }

	Scene* m_owner;

	Math::Vector2  m_pos;        //座標
	Math::Vector2  m_move;       //移動量
	Math::Vector2  m_scale;
	const float Gravity = 1.0f;//重力
	const float JumpPow = 15.0f;//ジャンプ力
	const float MovePow = 5.0f;//移動力
	const float MovePowBoost = 4;

	//スクロール処理
	float scrollX;		//スクロールの位置管理
	float scrollMax;	//スクロールの最小
	float scrollMin;	//スクロールの最大

	bool m_jump;//ジャンプフラグ
	bool m_alive;
	int m_hp;
	float anim;
	float m_alpha;
	float m_delta;
	Math::Matrix   m_Mat;
	Math::Matrix   m_transMat;     //行列
	Math::Matrix   m_scaleMat;
	KdTexture* m_tex;  //テクスチャ(ポインタ)
	int changeCount;
	bool standFlg;
	int standCount;
	bool m_inv;	//無敵時間Flg
	int m_invTime;//無敵時間
};