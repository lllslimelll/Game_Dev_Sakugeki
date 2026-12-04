#include <DxLib.h>
#include "../../Engine/Input/Input.h"
#include "../../Engine/Scene/SceneManager.h"
#include "../../Engine/Core/Application.h"
#include "../../Engine/Debug/DebugSystem.h"
#include "../../Engine/GameObject/World.h"
#include "../Actor/Charactor/Player.h"
#include "../Actor/Camera.h"
#include "../Factory/StageFactory.h"
#include "../Factory/CameraFactory.h" 
#include "../Common/CollisionLayer.h"
#include "PauseScene.h"
#include "GameScene.h"

GameScene::GameScene(void)
	:
	SceneBase(),
	world_(std::make_unique<World>()),
	camera_(nullptr),
	player_(nullptr)
{
	CollisionManager& collisionMng = world_->GetCollisionManager();

	// カメラを作る
	camera_ = &CameraFactory::CreateMainCamera(*world_);

	// ステージ
	StageFactory::CreateGround(*world_);
	StageFactory::CreateTree(*world_);

	auto player = std::make_unique<Player>(*camera_, collisionMng);
	player_ = player.get();
	world_->AddObject(std::move(player));
}

GameScene::~GameScene(void)
{
	if (world_) { world_->Release(); }
}

void GameScene::Load(void)
{
	// 全オブジェクトの素材の読み込みを発行する
	world_->Load();
}

void GameScene::Init(void)
{
	SetMouseDispFlag(false);

	// 衝突レイヤーの設定
	CollisionLayer::SetupMatrix(world_->GetCollisionManager());
	// デバッグ用のレイヤー名を登録
	CollisionLayer::RegisterDebugNames(Application::GetInstance().GetDebugSystem());

	// 全オブジェクトの初期化
	world_->Init();

	// カメラはプレイヤーを追従
	camera_->ChangeMode(Camera::MODE::FOLLOW);
	camera_->SetFollow(&player_->GetTransform());
}

void GameScene::Update(void)
{
	world_->Update();

	// ポーズ
	if (input_.IsTriggered(Input::Command::PAUSE))
	{
		sceMng_.PushOverlay(std::make_unique<PauseScene>());
	}
}

void GameScene::Draw(void)
{
	DrawFormatString(0, 0, 0xffffff, L"ゲーム");

	camera_->SetBeforeDraw();
	world_->Draw();
}