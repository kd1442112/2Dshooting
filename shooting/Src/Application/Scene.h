#pragma once
#include "Player.h"

class Scene
{
private:

	// テクスチャ ・・・ 画像データ
	KdTexture playerTex;

	// 行列 ・・・ 座標などの情報
	int test = 0;

public:

	//インスタンス宣言
	Player m_player;

	// 初期設定
	void Init();

	// 解放
	void Release();

	// 更新処理
	void Update();

	// 描画処理
	void Draw2D();

	// GUI処理
	void ImGuiUpdate();

	Player* GetPlayer() { return &m_player; }

private:

	Scene() {}

public:
	static Scene& GetInstance()
	{
		static Scene instance;
		return instance;
	}
};

#define SCENE Scene::GetInstance()
