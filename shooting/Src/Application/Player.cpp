#include "Scene.h"

//自機初期化
void Player::Init()
{
	/*m_pos = { -400,-300 };
	m_move = { MovePow,0 };
	m_scale = { 1.2f,1.2f };
	m_jump = false;
	m_alive = true;
	standFlg = false;
	m_hp = 5;
	m_alpha = 1.0f;
	m_delta = -0.1f;*/
}

//自機更新
void Player::Update()
{
	//if (!m_alive)return;

	//無敵時間を減らす処理
	//if (m_inv)
	//{
	//	m_invTime--;
	//	//無敵時間が0より小さくなれば無敵Flgをfalseにする
	//	if (m_invTime < 0)
	//	{
	//		m_inv = false;
	//		m_alpha = 1.0f;
	//	}

	//	//アルファ値を0.5と1を往復させる
	//	m_alpha += m_delta;
	//	//アルファ値が0.5より小さければデルタ値を0.1増やす
	//	if (m_alpha <= 0.5) { m_delta = +0.1f; }
	//	//アルファ値が1より大きければデルタ値を0.1減らす
	//	else if (m_alpha >= 1) { m_delta = -0.1f; }

	//}


	//hpが０になったときFlgをfalseにする
	/*if (m_hp <= 0)
	{
		m_hp = 0;
		m_alive = false;
	}*/

	//座標確定処理
	//m_pos += m_move;

	//行列
	m_transMat = Math::Matrix::CreateTranslation(m_pos.x, m_pos.y, 0);
	m_scaleMat = Math::Matrix::CreateScale(m_scale.x, m_scale.y, 1); //拡大行列作成
	m_Mat = m_scaleMat * m_transMat;
}

//自機描画
void Player::Draw()
{
	//if (!m_alive)return;
	//行列をセットする
	SHADER.m_spriteShader.SetMatrix(m_Mat);
	//描画する
	SHADER.m_spriteShader.DrawTex(m_tex, Math::Rectangle(0, 0, 62, 52), 1.0f);
}

void Player::Action()
{
	//if (!m_alive)return;
}

//void Player::HitX(float posX, float moveX)
//{
//	m_pos.x = posX;
//	m_move.x = moveX;
//}
//
//void Player::HitY(float posY, float moveY, bool Jump)
//{
//	m_pos.y = posY;
//	m_move.y = moveY;
//	m_jump = Jump;
//}