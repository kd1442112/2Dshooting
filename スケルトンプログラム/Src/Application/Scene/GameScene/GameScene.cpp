#include "GameScene.h"
#include "../SceneManager.h"
#include "../../Object/Player/Player.h"
#include "../../Object/Enemy/Enemy.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Background/Background.h"
#include "../../Object/Score/Score.h"

void GameScene::Init()
{
	m_sceneChangeTimeFlg = false;

	//背景
	std::shared_ptr<Background> background;
	background = std::make_shared<Background>();	//インスタンス生成
	background->Init();								//初期化
	m_objList.push_back(background);				//リストへ追加

	//エネミー
	std::shared_ptr<Enemy> enemy;
	for (int i = 0; i < 1; ++i)					//最初に登場する敵の数を変える時はこのループの回数を変える
	{
		enemy = std::make_shared<Enemy>();		//インスタンス生成
		enemy->Init();
		enemy->SetOwner(this);
		m_objList.push_back(enemy);				//リストへ追加
	}

	//ボス
	std::shared_ptr<Boss> boss;
	boss = std::make_shared<Boss>();	//インスタンス生成
	boss->Init();							//初期化
	boss->SetOwner(this);
	m_objList.push_back(boss);			//リストへ追加

	//プレイヤー
	std::shared_ptr<Player> player;
	player = std::make_shared<Player>();	//インスタンス生成
	player->Init();							//初期化
	player->SetOwner(this);
	m_objList.push_back(player);			//リストへ追加

	//スコア
	std::shared_ptr<Score> score;
	score = std::make_shared<Score>();	//インスタンス生成
	score->Init();							//初期化
	score->SetOwner(this);
	m_objList.push_back(score);			//リストへ追加

	m_timeTex[0].Load("Asset/Textures/GameScene/UI/number2.png");
	m_timeTex[1].Load("Asset/Textures/GameScene/UI/number3.png");
}

void GameScene::PreUpdate()
{
	//イテレータ作成 auto版
	auto it = m_objList.begin();

	while (it != m_objList.end())	// end() は 最後の要素の1個後ろを返す
	{
		// オブジェクトの有効チェック
		if ((*it)->GetAliveFlg() == false)
		{
			// 無効なオブジェクトをリストから削除
			it = m_objList.erase(it);
		}
		else
		{
			it++;	// 次の要素へイテレータを進める
		}
	}

	// ↑のループ式の後には有効なオブジェクトだけのリストに整理されている
}


void GameScene::Update()
{
	m_gameTime -= 1 / 60.0f;
	if (m_gameTime <= 0)
	{
		m_gameTime = 0;
		m_sceneChangeTimeFlg = true;
	}

	/*if (GetAsyncKeyState('6') & 0x8000)
	{
		m_gameTime = 60;
	}
	if (GetAsyncKeyState('5') & 0x8000)
	{
		m_gameTime = 50;
	}
	if (GetAsyncKeyState('4') & 0x8000)
	{
		m_gameTime = 40;
	}
	if (GetAsyncKeyState('3') & 0x8000)
	{
		m_gameTime = 30;
	}
	if (GetAsyncKeyState('2') & 0x8000)
	{
		m_gameTime = 20;
	}
	if (GetAsyncKeyState('1') & 0x8000)
	{
		m_gameTime = 10;
	}*/

	m_prevSceneChangeTime--;
	if (m_prevSceneChangeTime <= 0)
	{
		m_prevSceneChangeTime = 0;
	}

	//敵出現(オブジェクト生成後リストに追加)
	if (!m_sceneChangeTimeFlg)
	{
		if (rand() % 100 < 1)
		{
			std::shared_ptr<Enemy> enemy;
			enemy = std::make_shared<Enemy>();	//インスタンス生成
			enemy->Init();						//初期化
			enemy->SetOwner(this);				// 生成した敵の所有者（シーン）を設定
			m_objList.push_back(enemy);			//リストへ追加
		}
	}

	// 全オブジェクトの更新関数を呼ぶ
	for (int i = 0; i < m_objList.size(); ++i)
	{
		m_objList[i]->Update();
	}
	
	for (auto& obj : m_objList)
	{
		//プレイヤーまたはボスが倒されたらシーン遷移用時間管理フラグON
		if (obj->GetObjectType() == BaseObject::ObjectType::Boss)
		{
			if (obj->GetHP() <= 0 && !obj->GetAliveFlg())
			{
				m_clearSceneFlg = true;
			}
		}
		else if (obj->GetObjectType() == BaseObject::ObjectType::Player)
		{
			if (obj->GetHP() <= 0 && !obj->GetAliveFlg())
			{
				m_sceneChangeTimeFlg = true;
			}
		}
	}
	
	//配列に各桁の数値を格納
	//unsigned long tmp = m_gameTime;
	//for (int i = maxDigits - 1; i >= 0; --i)
	//{
	//	//下位の桁から抽出し、配列に格納
	//	m_digits[i] = tmp % 10;
	//}

	//シーン遷移
	if (m_sceneChangeTimeFlg)
	{
		m_nextSceneChangeTime++;
		if (m_nextSceneChangeTime >= 30)
		{
			SceneManager::Instance().SetNextScene(SceneManager::SceneType::Result);
			m_nextSceneChangeTime = 30;
		}
	}

	if (m_clearSceneFlg)
	{
		m_nextSceneChangeTime++;
		if (m_nextSceneChangeTime >= 30)
		{
			SceneManager::Instance().SetNextScene(SceneManager::SceneType::Clear);
			m_nextSceneChangeTime = 30;
		}
	}

	//シーン切り替えテスト

	if (GetAsyncKeyState('T') & 0x8000)
	{
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Title);
	}

	if (GetAsyncKeyState('0') & 0x8000)
	{
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Result);
	}

	if(GetAsyncKeyState('C') & 0x8000)
	{
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Clear);
	}
}

void GameScene::Draw()
{
	// 全オブジェクトの描画関数を呼ぶ
	for (int i = 0; i < m_objList.size(); ++i)
	{
		m_objList[i]->Draw();
	}

	/*Math::Color gameSceneColor = { 0,0,0,1 };
	SHADER.m_spriteShader.DrawBox(0, 340, 1280, 30, &gameSceneColor, true);*/
	m_objList[3]->Draw();	//プレイヤーの描画関数を呼ぶ

	Math::Rectangle rcTime1;
	if (m_gameTime >= 59)
	{
		rcTime1 = { 0, 3 + 55 * 6,82,55 };
	}
	else if (m_gameTime >= 49)
	{
		rcTime1 = { 0, 5 + 55 * 5,82,55 };
	}
	else if (m_gameTime >= 39)
	{
		rcTime1 = { 0, 7 + 55 * 4,82,55 };
	}
	else if (m_gameTime >= 29)
	{
		rcTime1 = { 0, 10 + 55 * 3,82,55 };
	}
	else if (m_gameTime >= 19)
	{
		rcTime1 = { 0, 10 + 55 * 2,82,55 };
	}
	else if (m_gameTime >= 9)
	{
		rcTime1 = { 0, 10 + 55 * 1,82,55 };
	}
	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_timeTex[0], 0, 330, 32, 32, &rcTime1);

	Math::Rectangle rcTime2;
	if (m_gameTime == 0) {
		rcTime2 = { 0, -3 + 495,82,55 };
	}
	if (m_gameTime <= 60 && m_gameTime > 59 || m_gameTime <= 50 && m_gameTime > 49 || m_gameTime <= 40 && m_gameTime > 39 || m_gameTime <= 30 && m_gameTime > 29 || m_gameTime <= 20 && m_gameTime > 19 || m_gameTime <= 10 && m_gameTime > 9)
	{
		rcTime2 = { 0, -3 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 59 && m_gameTime > 58 || m_gameTime <= 49 && m_gameTime > 48 || m_gameTime <= 39 && m_gameTime > 38 || m_gameTime <= 29 && m_gameTime > 28 || m_gameTime <= 19 && m_gameTime > 18 || m_gameTime <= 9 && m_gameTime > 8)
	{
		rcTime2 = { 0, 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 58 && m_gameTime > 57 || m_gameTime <= 48 && m_gameTime > 47 || m_gameTime <= 38 && m_gameTime > 37 || m_gameTime <= 28 && m_gameTime > 27 || m_gameTime <= 18 && m_gameTime > 17 || m_gameTime <= 8 && m_gameTime > 7)
	{
		rcTime2 = { 0, 2 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 57 && m_gameTime > 56 || m_gameTime <= 47 && m_gameTime > 46 || m_gameTime <= 37 && m_gameTime > 36 || m_gameTime <= 27 && m_gameTime > 26 || m_gameTime <= 17 && m_gameTime > 16 || m_gameTime <= 7 && m_gameTime > 6)
	{
		rcTime2 = { 0, 4 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 56 && m_gameTime > 55 || m_gameTime <= 46 && m_gameTime > 45 || m_gameTime <= 36 && m_gameTime > 35 || m_gameTime <= 26 && m_gameTime > 25 || m_gameTime <= 16 && m_gameTime > 15 || m_gameTime <= 6 && m_gameTime > 5)
	{
		rcTime2 = { 0, 6 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 55 && m_gameTime > 54 || m_gameTime <= 45 && m_gameTime > 44 || m_gameTime <= 35 && m_gameTime > 34 || m_gameTime <= 25 && m_gameTime > 24 || m_gameTime <= 15 && m_gameTime > 14 || m_gameTime <= 5 && m_gameTime > 4)
	{
		rcTime2 = { 0, 8 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 54 && m_gameTime > 53 || m_gameTime <= 44 && m_gameTime > 43 || m_gameTime <= 34 && m_gameTime > 33 || m_gameTime <= 24 && m_gameTime > 23 || m_gameTime <= 14 && m_gameTime > 13 || m_gameTime <= 4 && m_gameTime > 3)
	{
		rcTime2 = { 0, 10 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 53 && m_gameTime > 52 || m_gameTime <= 43 && m_gameTime > 42 || m_gameTime <= 33 && m_gameTime > 32 || m_gameTime <= 23 && m_gameTime > 22 || m_gameTime <= 13 && m_gameTime > 12 || m_gameTime <= 3 && m_gameTime > 2)
	{
		rcTime2 = { 0, 12 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 52 && m_gameTime > 51 || m_gameTime <= 42 && m_gameTime > 41 || m_gameTime <= 32 && m_gameTime > 31 || m_gameTime <= 22 && m_gameTime > 21 || m_gameTime <= 12 && m_gameTime > 11 || m_gameTime <= 2 && m_gameTime > 1)
	{
		rcTime2 = { 0, 14 + 55 * ((int)m_gameTime % 10),82,55 };
	}
	if (m_gameTime <= 51 && m_gameTime > 50 || m_gameTime <= 41 && m_gameTime > 40 || m_gameTime <= 31 && m_gameTime > 30 || m_gameTime <= 21 && m_gameTime > 20 || m_gameTime <= 11 && m_gameTime > 10 || m_gameTime <= 1 && m_gameTime > 0)
	{
		rcTime2 = { 0, 16 + 55 * ((int)m_gameTime % 10),82,55 };
	}

	KdShaderManager::GetInstance().m_spriteShader.DrawTex(
		&m_timeTex[1], 24, 330, 32, 32, &rcTime2);

	//スコア表示
	//for (int i = 0; i < maxDigits; ++i)
	//{
	//	Math::Rectangle rc = { 7 * m_digits[i],0,7,10 };

	//	float posX = -300;

	//	//桁別に表示(サイズ10倍で表示)
	//	KdShaderManager::GetInstance().m_spriteShader.DrawTex
	//	(&m_tex, posX + (i * 70), 0, 70, 100, &rc);			//x,y,幅,高さ
	//}

	Math::Color prevSceneColor = { 0,0,0, m_prevSceneChangeTime / 30.0f };
	SHADER.m_spriteShader.DrawBox(0, 0, 1280, 720, &prevSceneColor, true);

	/*Math::Rectangle rcTime;
	if (gameTime >= 60)
	{
		rcTime = { 69 * 7,0,69 * 8,61 };
		SHADER.m_spriteShader.DrawTex(&m_timeTex, 10, 10, &rcTime);
	}
	else if (gameTime >= 50)
	{
		rcTime = { 69 * 5,0,69 * 6,61 };
		SHADER.m_spriteShader.DrawTex(&m_timeTex, 10, 10, &rcTime);
	}*/

	if (m_sceneChangeTimeFlg)
	{
		Math::Color nextSceneColor = { 0,0,0, m_nextSceneChangeTime / 30.0f };
		SHADER.m_spriteShader.DrawBox(0, 0, 1280, 720, &nextSceneColor, true);
	}
}

void GameScene::Release()
{

}
