#include "../../../Engine/Resource/ResourceManager.h"
#include "../../../Engine/Utility/AsoUtility.h"
#include "../../../Engine/Component/Mesh.h"
#include "../../../Engine/Component/MeshRenderer.h"
#include "../../../Engine/Common/Transform.h"
#include "../../../Engine/Component/Collider/CollisionManager.h"
#include "../../../Engine/Component/Collider/MeshCollider.h"
#include "../../../Engine/Component/Collider/CircleBoundaryCollider.h" 
#include "../../../Game/Common/CollisionLayer.h"
#include "Ground.h"

Ground::Ground(CollisionManager& collisionMng)
	:
	GameObject()
{
	auto* mesh = AddComponent<Mesh>(ResourceManager::SRC::STAGE_GROUND);   // Tree は STAGE_TREE
	AddComponent<MeshCollider>(*mesh, collisionMng, CollisionLayer::GROUND);
	AddComponent<MeshRenderer>(*mesh,
		ResourceManager::SRC::SHADER_VS_GROUND, ResourceManager::SRC::SHADER_PS_GROUND);
}

Ground::~Ground(void)
{
}

void Ground::Update(void)
{
}

void Ground::InitTransform(void)
{
	transform_.scl = Vector3::ONE;
	transform_.pos = Vector3::ZERO;

	transform_.Update();
}