#pragma once

#include "../BaseScene/BaseScene.h"

class BaseObject;

class GameScene : public BaseScene {

public:

	GameScene() { Init(); }
	~GameScene() {}

	void Init()			override;
	void PreUpdate();	//更新を呼ぶ前の処理
	void Update()		override;
	void Draw()			override;
	void Release()		override;

	//全オブジェクトのリストを取得
	std::vector<std::shared_ptr<BaseObject>> GetObjList()
	{
		return m_objList;
	}

	//オブジェクトリストにオブジェクトを追加
	void AddObject(std::shared_ptr<BaseObject> _obj)
	{
		//リストの末尾に引数で渡された１要素を追加
		m_objList.push_back(_obj);
	}

	int GetScore() { return m_score; }

private:

	//全てのオブジェクトを可変長配列で管理
	std::vector<std::shared_ptr<BaseObject>> m_objList;

	//static const int maxDigits = 2;
	float m_gameTime = 60;
	//int m_digits[maxDigits] = {};

	KdTexture m_timeTex[2];
	int m_score = 0;		//スコア
};