#include <algorithm>
#include "Engine/Physics/CollisionManager.h"
#include "Engine/GameObject/GameObject.h"
#include "Engine/GameObject/World.h"

World::World(void)
	:
	collisionMng_(std::make_unique<CollisionManager>()),
	objects_(),
	pendingObjects_(),
	destroyQueue_(),
	isStarted_(false)
{
}

World::~World(void)
{
}

GameObject& World::CreateObject(void)
{
	auto object = std::make_unique<GameObject>(*this);
	GameObject& ret = *object;

	if (isStarted_)
	{
		pendingObjects_.push_back(std::move(object));
	}
	else
	{
		objects_.push_back(std::move(object));
	}

	return ret;
}

void World::Destroy(GameObject& object)
{
	// 同じオブジェクトを二重に予約しない
	if (std::find(destroyQueue_.begin(), destroyQueue_.end(), &object) != destroyQueue_.end())
	{
		return;
	}

	destroyQueue_.push_back(&object);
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
	// ここから後に作られたものは予約に回す
	isStarted_ = true;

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

	DestroyQueuedObjects();
	AddPendingObjects();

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

	// 待っているものは Load も Init もしていないので、Release は呼ばずに捨てる
	pendingObjects_.clear();
	destroyQueue_.clear();
}


CollisionManager& World::GetCollisionManager(void)
{
	return *collisionMng_;
}

void World::DestroyQueuedObjects(void)
{
	// Release の中で新しく Destroy されたものは次のフレームに回すため、先に取り出す
	std::vector<GameObject*> targets;
	targets.swap(destroyQueue_);

	for (GameObject* target : targets)
	{
		auto isTarget = [target](const std::unique_ptr<GameObject>& object) { return object.get() == target; };

		// 同じフレームに作って消したものは、まだ準備していないのでそのまま捨てる
		auto pending = std::find_if(pendingObjects_.begin(), pendingObjects_.end(), isTarget);
		if (pending != pendingObjects_.end())
		{
			pendingObjects_.erase(pending);
			continue;
		}

		auto it = std::find_if(objects_.begin(), objects_.end(), isTarget);
		if (it == objects_.end()) { continue; }

		(*it)->Release();
		objects_.erase(it);
	}
}

void World::AddPendingObjects(void)
{
	// 準備の中で新しく作られたものは次のフレームに回すため、先に取り出す
	std::vector<std::unique_ptr<GameObject>> objects;
	objects.swap(pendingObjects_);

	for (auto& object : objects)
	{
		object->Load();
		object->Init();
		objects_.push_back(std::move(object));
	}
}