#pragma once
#include "TitleScene.h"
#include "GameScene.h"

class SceneManager {

public:

	static SceneManager& GetInstance() {

		static SceneManager instance;
		return instance;
	}

	void ChangeState(State* newState) {
		delete currentState;
		currentState = newState;
	}

	void Update() {
		
		currentState->Update();
	}

	void Draw() {

		currentState->Draw();
	}

private:

	SceneManager() {}
	
	State* currentState = nullptr;
};

#define SCENEMANAGER SceneManager::GetInstance()