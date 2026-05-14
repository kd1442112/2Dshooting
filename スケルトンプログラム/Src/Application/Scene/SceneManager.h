#pragma once

//前方宣言
class BaseScene;

class SceneManager
{
public:

	//シーン情報
	//enumは列挙型→int型の羅列
	enum SceneType
	{
		Title,
		Game,
		Result,
		Clear,
	};

	void PreUpdate();
	void Update();
	void Draw();

	//次のシーンを予約
	void SetNextScene(SceneType _nextScene)
	{
		m_nextSceneType = _nextScene;
	}
	//現在のシーンを取得
	SceneType GetCurrentSceneType()const
	{
		return m_currentSceneType;
	}

private:

	//保守性を高めるために他で呼べないようにする
	void Init();
	void Release();
	void ChangeScene(SceneType _sceneType);

	//変数
	std::shared_ptr<BaseScene> m_currentScene;	//現在のシーンを管理しているポインタ

	SceneType m_currentSceneType = SceneType::Title;	//現在のシーンの種類
	SceneType m_nextSceneType = m_currentSceneType;		//次のシーンの種類

	//シングルトンパターン(デザインパターン)
	//(実体が1つしかないことを保証するデザインパターン)
	//ただし何でもかんでもシングルトンにしない
private:

	SceneManager() { Init(); }
	~SceneManager() { Release(); }

public:

	static SceneManager& Instance()
	{
		static SceneManager instance;
		return instance;
	}

};