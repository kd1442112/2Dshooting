#pragma once
#include "State.h"

class TitleScene :public State{

public:

	TitleScene() {}
	~TitleScene() {}

	void Update()override;
	void Draw()override;
};