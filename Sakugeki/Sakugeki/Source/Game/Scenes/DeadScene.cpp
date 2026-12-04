#include <memory>
#include <DxLib.h>
#include "../../Engine/Input/Input.h"
#include "../../Engine/Audio/Audio.h"
#include "../../Engine/Scene/SceneManager.h"
#include "../../Game/Scenes/GameScene.h"
#include "../../Game/Scenes/TitleScene.h"
#include "DeadScene.h"


DeadScene::DeadScene()
	:
	SceneBase()
{
}

DeadScene::~DeadScene()
{
}

void DeadScene::Init(void)
{
}

void DeadScene::Update(void)
{
	UpdateMenu();
}

void DeadScene::Draw(void)
{
	DrawMenu();
}

void DeadScene::UpdateMenu(void)
{
}

void DeadScene::DrawMenu(void)
{
}
