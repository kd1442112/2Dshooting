#include "main.h"
#include "Scene.h"
#include "SceneManager.h"

void Scene::Draw2D()
{
	SCENEMANAGER.Draw();
}

void Scene::Update()
{
	SCENEMANAGER.Update();

	if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
		SCENEMANAGER.ChangeState(new GameScene());
		m_player.Init();
		playerTex.Load("Texture/player.png");
		m_player.SetTex(&playerTex);
	}

	if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
		SCENEMANAGER.ChangeState(new TitleScene());
	}
	
}

void Scene::Init()
{
	SCENEMANAGER.ChangeState(new TitleScene());
}

void Scene::Release()
{
	playerTex.Release();
}

void Scene::ImGuiUpdate()
{
	return;

	ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_Once);

	// デバッグウィンドウ
	if (ImGui::Begin("Debug Window"))
	{
		ImGui::Text("FPS : %d", APP.m_fps);
	}
	ImGui::End();
}
