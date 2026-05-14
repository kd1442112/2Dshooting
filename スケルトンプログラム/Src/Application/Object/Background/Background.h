#pragma once

#include "../BaseObject.h"

class Background :public BaseObject
{
public:

	Background() {}
	~Background() override { Release(); }

	//基底クラスの仮想関数をオーバーライド
	//override指定子は無くてもオーバーライドはされるが
	//overrideしているかどうかを判別する目的でつけるべき (可読性の問題もある)
	void Update()	override;
	void Draw()		override;
	void Init()		override;

private:

	void Release()  override;

	//背景2枚目の座標(m_posは1枚目の座標)
	Math::Vector2 m_pos2;

	//地面(背景3枚目)
	KdTexture groundTex;
	Math::Vector2 m_groundPos[2];	//地面の座標
};