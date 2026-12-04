#include <memory>
#include "../../Engine/Math/Vector3.h"
#include "../../Engine/GameObject/GameObject.h"
#include "../../Engine/GameObject/World.h"
#include "../../Engine/Component/Collider/CollisionManager.h"
#include "../../Engine/Component/Collider/SphereCollider.h"
#include "../Actor/Camera.h"
#include "../Common/CollisionLayer.h"
#include "CameraFactory.h"

namespace
{
	// ƒJƒƒ‰‚Ì‘Ìi‹…j‚Ì”¼Œa
	constexpr float COL_RADIUS = 50.0f;
}

Camera& CameraFactory::CreateMainCamera(World& world)
{
	CollisionManager& collisionMng = world.GetCollisionManager();

	GameObject& object = world.AddObject(std::make_unique<GameObject>());

	auto* collider = object.AddComponent<SphereCollider>(
		collisionMng, CollisionLayer::CAMERA, Vector3::ZERO, COL_RADIUS);

	return *object.AddComponent<Camera>(collisionMng, *collider);
}