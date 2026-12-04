#include <memory>
#include "../../Engine/Resource/ResourceManager.h"
#include "../../Engine/GameObject/GameObject.h"
#include "../../Engine/GameObject/World.h"
#include "../../Engine/Component/Mesh.h"
#include "../../Engine/Component/MeshRenderer.h"
#include "../../Engine/Component/Collider/MeshCollider.h"
#include "../Common/CollisionLayer.h"
#include "StageFactory.h"

using SRC = ResourceManager::SRC;

GameObject& StageFactory::CreateGround(World& world)
{
	GameObject& object = world.AddObject(std::make_unique<GameObject>());

	auto* mesh = object.AddComponent<Mesh>(SRC::STAGE_GROUND);
	object.AddComponent<MeshCollider>(*mesh, world.GetCollisionManager(), CollisionLayer::GROUND);
	object.AddComponent<MeshRenderer>(*mesh, SRC::SHADER_VS_GROUND, SRC::SHADER_PS_GROUND);

	return object;
}

GameObject& StageFactory::CreateTree(World& world)
{
	GameObject& object = world.AddObject(std::make_unique<GameObject>());

	auto* mesh = object.AddComponent<Mesh>(SRC::STAGE_TREE);
	object.AddComponent<MeshCollider>(*mesh, world.GetCollisionManager(), CollisionLayer::TREE);
	object.AddComponent<MeshRenderer>(*mesh, SRC::SHADER_VS_TREE, SRC::SHADER_PS_TREE);

	return object;
}