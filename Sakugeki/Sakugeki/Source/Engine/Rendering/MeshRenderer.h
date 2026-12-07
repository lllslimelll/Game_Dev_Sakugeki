#pragma once
#include <memory>
#include "Engine/Resource/ResourceManager.h"
#include "Engine/GameObject/Component.h"

class Mesh;
class Material;
class ModelRenderer;

// モデルを描画する部品
// 持ち主の Transform のモデルを、指定したシェーダーで描画する
class MeshRenderer : public Component
{
public:

	// コンストラクタ
	// gameObject   : 持ち主の GameObject
	// vertexShader : 頂点シェーダー
	// pixelShader  : ピクセルシェーダー
	MeshRenderer(GameObject& gameObject, const Mesh& mesh,
		ResourceManager::SRC vertexShader, ResourceManager::SRC pixelShader);

	// デストラクタ
	~MeshRenderer() override;

	// ロード
	void Load() override;

	// 初期化
	void Init() override;

	// 描画
	void Draw() override;

private:

	const Mesh& mesh_;

	// 使うシェーダー
	ResourceManager::SRC vertexShader_;
	ResourceManager::SRC pixelShader_;

	// マテリアル
	std::unique_ptr<Material> material_;

	// 描画
	std::unique_ptr<ModelRenderer> renderer_;
};