#include <DxLib.h>
#include "Engine/GameObject/Transform.h"
#include "Engine/GameObject/GameObject.h"
#include "Engine/Rendering/Mesh.h"

Mesh::Mesh(GameObject& gameObject, ResourceManager::SRC src)
	:
	Component(gameObject),
	src_(src),
	handle_(-1)
{
}

Mesh::~Mesh(void)
{
}

void Mesh::Load(void)
{
	handle_ = ResourceManager::GetInstance().Load(src_).handleId_;
}

void Mesh::Init(void)
{
	ApplyTransform();
}

void Mesh::Update(void)
{
	ApplyTransform();
}

int Mesh::GetHandle(void) const
{
	return handle_;
}

bool Mesh::HasHandle(void) const
{
	return handle_ != -1;
}

void Mesh::ApplyTransform(void)
{
	if (!HasHandle()) { return; }

	// ‚¿å‚Ì Transform ‚Ìs—ñ‚ğƒ‚ƒfƒ‹‚É”½‰f‚·‚é
	MV1SetMatrix(handle_, gameObject_.GetTransform().GetMatrix().ToMATRIX());
}