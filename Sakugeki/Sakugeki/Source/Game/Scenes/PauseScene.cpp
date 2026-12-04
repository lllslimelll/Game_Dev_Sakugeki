#include <DxLib.h>
#include "../../Engine/Core/Application.h"
#include "../../Engine/Input/Input.h"
#include "../../Engine/Audio/Audio.h"
#include "../../Engine/Scene/SceneManager.h"
#include "../../Game/Scenes/TitleScene.h"
#include "PauseScene.h"

PauseScene::PauseScene()
	:
	SceneBase()
{
}

PauseScene::~PauseScene()
{
	SetMouseDispFlag(false);
}

void PauseScene::Init()
{
	SetMouseDispFlag(true);
}

void PauseScene::Update()
{
	// ポーズ / キャンセルで閉じる
	if (input_.IsTriggered(Input::Command::PAUSE) ||
		input_.IsTriggered(Input::Command::CANCEL))
	{
		sceMng_.PopOverlay();
		return;
	}
}

void PauseScene::Draw()
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
	DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y, 0x000000, true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void PauseScene::UpdateMenu(void)
{
}

void PauseScene::DrawMenu(void)
{
}
