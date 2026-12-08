#include "Engine/GameObject/GameObject.h"

GameObject::GameObject(World& world)
	:
	world_(world),
	transform_()
{
}

GameObject::~GameObject()
{
}

void GameObject::Load()
{
	for (auto& component : components_)
	{
		component->Load();
	}
}

void GameObject::Init()
{
	// コンポーネントの初期化
	for (auto& component : components_)
	{
		component->Init();
	}
}

void GameObject::Update()
{
	// コンポーネントの更新
	for (auto& component : components_)
	{
		if (!component->IsEnabled()) { continue; }
		component->Update();
	}

	// モデル制御更新
	transform_.Update();
}

void GameObject::LateUpdate()
{
	for (auto& component : components_)
	{
		if (!component->IsEnabled()) { continue; }
		component->LateUpdate();
	}
}

void GameObject::Draw()
{
	// コンポーネントの描画
	for (auto& component : components_)
	{
		if (!component->IsEnabled()) { continue; }
		component->Draw();
	}
}

void GameObject::Release()
{
	// コンポーネントの解放
	for (auto& component : components_)
	{
		component->Release();
	}

	transform_.Release();
}

const Transform& GameObject::GetTransform() const
{
	return transform_;
}

Transform& GameObject::GetTransform()
{
	return transform_;
}

World& GameObject::GetWorld(void)
{
	return world_;
}