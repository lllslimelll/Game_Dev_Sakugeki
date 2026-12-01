#include <memory>
#include "../../../Engine/Common/Transform.h"
#include "../../../Engine/Resource/ResourceManager.h"
#include "../../../Engine/Scene/SceneManager.h"
#include "../../../Engine/Math/UtilityMath.h"
#include "../../../Engine/Component/Collider/CapsuleCollider.h"
#include "../../../Engine/Component/Collider/CollisionManager.h"
#include "../../../Engine/Component/Mesh.h"
#include "../../../Engine/Component/MeshRenderer.h"
#include "../../../Engine/Component/Animator.h"
#include "../../../Game/Component/PlayerController.h"
#include "../../../Engine/Component/CharacterMover.h"
#include "../../../Engine/Component/CharacterController.h"
#include "../../../Engine/Component/Health.h"  
#include "../../../Game/Scenes/TitleScene.h"
#include "../../../Game/Common/CollisionLayer.h"
#include "../../../Game/Actor/Charactor/Player.h"

Player::Player(const Camera& camera, CollisionManager& collisionMng)
	:
	GameObject()
{
	using SRC = ResourceManager::SRC;
	using AnimType = PlayerController::ANIM_TYPE;

	auto* controller = AddComponent<PlayerController>(camera);
	auto* mover = AddComponent<CharacterMover>();
	AddComponent<CharacterController>(collisionMng);
	auto* mesh = AddComponent<Mesh>(SRC::PLAYER);

	// 体力。死んだら操作を受け付けない
	auto* health = AddComponent<Health>(MAX_HP);
	health->SetOnDeath([controller]() 
		{ 
		SceneManager::GetInstance().ChangeScene(std::make_unique<TitleScene>());
		controller->SetEnabled(false); 
		});

	// カプセルコライダ
	AddComponent<CapsuleCollider>(collisionMng, CollisionLayer::PLAYER,
		COL_CAPSULE_TOP_LOCAL_POS, COL_CAPSULE_DOWN_LOCAL_POS, COL_CAPSULE_RADIUS);

	// 見た目
	AddComponent<MeshRenderer>(*mesh, SRC::SHADER_VS_PLAYER, SRC::SHADER_PS_PLAYER);
	auto* animator = AddComponent<Animator>(*mesh);
	animator->Add(static_cast<int>(AnimType::IDLE), 20.0f, SRC::ANIM_IDLE);
	animator->Add(static_cast<int>(AnimType::RUN), 40.0f, SRC::ANIM_RUN);
	animator->Add(static_cast<int>(AnimType::JUMP), 20.0f, SRC::ANIM_JUMP);

	mover->SetMaxWalkSpeed(MAX_WALK_SPEED);
	mover->SetJumpSpeed(JUMP_SPEED);
}

Player::~Player(void)
{
}

void Player::InitTransform(void)
{
	// 大きさ
	transform_.scl = { 1.3f,1.3f,1.3f };

	// Y軸を180度
	transform_.quaRotLocal = Quaternion::AngleAxis(UtilityMath::DegToRadF(180.0f), Vector3::DIR_UP);

	transform_.Update();
}

void Player::InitPost(void)
{
	transform_.Update();
}
