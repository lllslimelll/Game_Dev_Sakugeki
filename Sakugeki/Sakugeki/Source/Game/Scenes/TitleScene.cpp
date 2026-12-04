#include <memory>
#include <DxLib.h>
#include "../../Engine/Core/Application.h"
#include "../../Engine/Scene/SceneManager.h"
#include "../../Engine/Input/Input.h"
#include "../../Game/Scenes/GameScene.h"
#include "../Actor/Camera.h"
#include "TitleScene.h"

TitleScene::TitleScene(void)
	:
	SceneBase()
{
}

TitleScene::~TitleScene(void)
{
}

void TitleScene::Load(void)
{
}

void TitleScene::Init(void)
{
	SetMouseDispFlag(true);
}

void TitleScene::Update(void)
{
}

// 描画
void TitleScene::Draw(void)
{
	DrawFormatString(0, 0, 0xffffff, L"タイトル");
}

void TitleScene::DrawTitle(void) const
{
}

void TitleScene::DrawMenu(void) const
{
}
