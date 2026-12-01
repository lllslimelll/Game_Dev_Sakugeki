#include "../Common/Transform.h"
#include "../GameObject/GameObject.h"
#include "../../Engine/Component/Mesh.h"
#include "../Renderer/Material.h"
#include "../Renderer/ModelRenderer.h"
#include "MeshRenderer.h"

MeshRenderer::MeshRenderer(GameObject& gameObject, const Mesh& mesh,
	ResourceManager::SRC vertexShader, ResourceManager::SRC pixelShader)
	:
	Component(gameObject),
	mesh_(mesh),
	vertexShader_(vertexShader),
	pixelShader_(pixelShader),
	material_(nullptr),
	renderer_(nullptr)
{
}

MeshRenderer::~MeshRenderer()
{
}

void MeshRenderer::Load(void)
{
	auto& resMng = ResourceManager::GetInstance();
	resMng.Load(vertexShader_);
	resMng.Load(pixelShader_);
}

void MeshRenderer::Init(void)
{
	material_ = std::make_unique<Material>(vertexShader_, 0, pixelShader_, 0);
	renderer_ = std::make_unique<ModelRenderer>(*material_);
}

void MeshRenderer::Draw(void)
{
	renderer_->Draw(mesh_.GetHandle());
}