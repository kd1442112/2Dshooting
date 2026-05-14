#pragma once

#include "../State.h"

//全てのシーンの親(基底)クラス
class BaseScene :public State
{
public:

	BaseScene() {}
	virtual ~BaseScene() {}

	//virtual...上書きを前提とする関数
	virtual void Init();
	virtual void Update();
	virtual void Draw();
	virtual void Release();

	//このクラスと派生先のクラス内からのみアクセス可
protected:

	virtual void PreSceneChange();		//シーン遷移用準備関数
	virtual void PreTitleSceneChange();

	KdTexture		m_tex;				//テクスチャ
	Math::Vector2	m_pos = {};			//座標

	//シーン遷移用時間管理
	float m_prevSceneChangeTime = 30;
	float m_nextSceneChangeTime = 0;
	bool m_sceneChangeTimeFlg = false;	//シーン遷移用時間管理フラグ
	bool m_clearSceneFlg = false;				//シーン遷移用フラグ
};