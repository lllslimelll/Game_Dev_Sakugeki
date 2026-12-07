#include "Engine/Component/Collider/CollisionManager.h"
#include "Engine/GameObject/GameObject.h"
#include "Engine/GameObject/World.h"

World::World(void)
	:
	collisionMng_(std::make_unique<CollisionManager>()),
	objects_()
{
}

World::~World(void)
{
}

GameObject& World::AddObject(std::unique_ptr<GameObject> object)
{
	objects_.push_back(std::move(object));
	return *objects_.back();
}

void World::Load(void)
{
	for (auto& object : objects_)
	{
		object->Load();
	}
}

void World::Init(void)
{
	for (auto& object : objects_)
	{
		object->Init();
	}
}

void World::Update(void)
{
	for (auto& object : objects_)
	{
		object->Update();
	}

	for (auto& object : objects_)
	{
		object->LateUpdate();
	}

	// 全員の更新が終わった後に、コライダーの形をデバッグ表示へ渡す
	collisionMng_->AddDebugShapes();
}

void World::Draw(void)
{
	for (auto& object : objects_)
	{
		object->Draw();
	}
}

void World::Release(void)
{
	for (auto& object : objects_)
	{
		object->Release();
	}
}

CollisionManager& World::GetCollisionManager(void)
{
	return *collisionMng_;
}