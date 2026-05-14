#include "Score.h"
#include "../../Scene/GameScene/GameScene.h"
#include "../Enemy/Enemy.h"
#include "../Boss/Boss.h"

void Score::Init()
{
	m_tex.Load("Asset/Textures/GameScene/UI/number.png");
}

void Score::Update()
{
	
	/*if (!enemy->GetAliveFlg())
	{
		m_score += 100;
	}
	else if (!boss->GetAliveFlg())
	{
		m_score += 1000;
	}*/
}

void Score::Draw()
{
}

void Score::Release()
{
}
