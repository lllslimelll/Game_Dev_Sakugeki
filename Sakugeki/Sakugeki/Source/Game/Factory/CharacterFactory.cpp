#include <memory>
#include "../../Engine/Resource/ResourceManager.h"
#include "../../Engine/Common/Transform.h"
#include "../../Engine/Math/Vector3.h"
#include "../../Engine/Math/Quaternion.h"
#include "../../Engine/Math/UtilityMath.h"
#include "../../Engine/GameObject/GameObject.h"
#include "../../Engine/GameObject/World.h"
#include "../../Engine/Component/Mesh.h"
#include "../../Engine/Component/MeshRenderer.h"
#include "../../Engine/Component/Animator.h"
#include "../../Engine/Component/CharacterMover.h"
#include "../../Engine/Component/CharacterController.h"
#include "../../Engine/Component/Collider/CollisionManager.h"
#include "../../Engine/Component/Collider/CapsuleCollider.h"
#include "../Component/PlayerController.h"
#include "../Common/CollisionLayer.h"
#include "CharacterFactory.h"

namespace
{
	// プレイヤーの調整値
	namespace PlayerParam
	{
		// 大きさ
		constexpr float SCALE = 1.3f;

		// 移動速度（単位 / 秒）
		constexpr float MAX_WALK_SPEED = 600.0f;

		// ジャンプの初速（単位 / 秒）
		constexpr float JUMP_SPEED = 350.0f;

		// 衝突判定用カプセル（上下の球の中心と半径）
		const Vector3 CAPSULE_TOP = { 0.0f, 110.0f, 0.0f };
		const Vector3 CAPSULE_BOTTOM = { 0.0f, 30.0f, 0.0f };
		constexpr float CAPSULE_RADIUS = 20.0f;
	}
}

GameObject& CharacterFactory::CreatePlayer(World& world, const Camera& camera)
{
	using AnimType = PlayerController::ANIM_TYPE;

	CollisionManager& collisionMng = world.GetCollisionManager();

	GameObject& object = world.AddObject(std::make_unique<GameObject>());

	// 大きさと向き
	Transform& transform = object.GetTransform();
	transform.scl = { PlayerParam::SCALE, PlayerParam::SCALE, PlayerParam::SCALE };
	transform.quaRotLocal = Quaternion::AngleAxis(UtilityMath::DegToRadF(180.0f), Vector3::DIR_UP);

	// 操作と移動
	object.AddComponent<PlayerController>(camera);
	auto* mover = object.AddComponent<CharacterMover>();
	mover->SetMaxWalkSpeed(PlayerParam::MAX_WALK_SPEED);
	mover->SetJumpSpeed(PlayerParam::JUMP_SPEED);
	object.AddComponent<CharacterController>(collisionMng);

	// モデル
	auto* mesh = object.AddComponent<Mesh>(ResourceManager::SRC::PLAYER);

	// 当たり判定
	object.AddComponent<CapsuleCollider>(collisionMng, CollisionLayer::PLAYER,
		PlayerParam::CAPSULE_TOP, PlayerParam::CAPSULE_BOTTOM, PlayerParam::CAPSULE_RADIUS);

	// 見た目
	object.AddComponent<MeshRenderer>(*mesh, ResourceManager::SRC::SHADER_VS_PLAYER, ResourceManager::SRC::SHADER_PS_PLAYER);
	auto* animator = object.AddComponent<Animator>(*mesh);
	animator->Add(static_cast<int>(AnimType::IDLE), 20.0f, ResourceManager::SRC::ANIM_IDLE);
	animator->Add(static_cast<int>(AnimType::RUN), 40.0f, ResourceManager::SRC::ANIM_RUN);
	animator->Add(static_cast<int>(AnimType::JUMP), 20.0f, ResourceManager::SRC::ANIM_JUMP);

	return object;
}