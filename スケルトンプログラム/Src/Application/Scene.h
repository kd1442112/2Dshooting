#pragma once

//前方宣言
class BaseScene;

class Scene
{	
public:

	// 初期設定
	void Init();

	// 解放
	void Release();

	//前更新処理
	void PreUpdate();

	// 更新処理
	void Update();

	// 描画処理
	void Draw2D();

	// GUI処理
	void ImGuiUpdate();

	//スマートポインタ
	//std::shared_ptr<BaseScene> m_nowScene;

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
