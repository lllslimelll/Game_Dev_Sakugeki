#include "../../../Engine/Resource/ResourceManager.h"
#include "../../../Engine/Component/Mesh.h"
#include "../../../Engine/Component/MeshRenderer.h"
#include "../../../Engine/Component/Collider/CircleBoundaryCollider.h"
#include "../../../Engine/Component/Collider/MeshCollider.h"
#include "../../../Engine/Utility/AsoUtility.h"
#include "../../../Engine/Common/Transform.h"
#include "../../../Game/Common/CollisionLayer.h"
#include "Tree.h"

Tree::Tree(CollisionManager& collisionMng)
	:
	GameObject()
{
	auto* mesh = AddComponent<Mesh>(ResourceManager::SRC::STAGE_TREE);  
	// â~é¸ÇÃã´äEê¸ÉRÉâÉCÉ_
	//AddComponent<CircleBoundaryCollider>(collisionMng, Collider::TAG::WALL, BOUNDARY_RADIUS);
	AddComponent<MeshCollider>(*mesh, collisionMng, CollisionLayer::TREE);
	AddComponent<MeshRenderer>(*mesh,
		ResourceManager::SRC::SHADER_VS_TREE, ResourceManager::SRC::SHADER_PS_TREE);
}

Tree::~Tree(void)
{
}

void Tree::Update(void)
{
}

void Tree::InitTransform(void)
{
	transform_.scl = Vector3::ONE;
	transform_.pos = Vector3::ZERO;

	transform_.Update();
}
