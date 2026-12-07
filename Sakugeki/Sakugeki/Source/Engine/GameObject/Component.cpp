#include "Engine/GameObject/GameObject.h"  
#include "Engine/GameObject/Component.h"

Component::Component(GameObject& gameObject)
	:
	gameObject_(gameObject),
	isEnabled_(true)
{
}

Component::~Component()
{
}

void Component::Load()
{
}

void Component::Init()
{
}

void Component::Update()
{
}

void Component::LateUpdate()
{
}

void Component::Draw()
{
}

void Component::Release()
{
}

GameObject& Component::GetGameObject()
{
	return gameObject_;
}

const GameObject& Component::GetGameObject() const
{
	return gameObject_;
}

Transform& Component::GetTransform()
{
	return gameObject_.GetTransform();
}

const Transform& Component::GetTransform() const
{
	return gameObject_.GetTransform();
}

void Component::SetEnabled(bool isEnabled)
{
	isEnabled_ = isEnabled;
}

bool Component::IsEnabled() const
{
	return isEnabled_;
}
