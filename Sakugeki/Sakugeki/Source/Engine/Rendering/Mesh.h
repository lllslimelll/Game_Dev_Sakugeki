#pragma once
#include "Engine/Resource/ResourceManager.h"
#include "Engine/GameObject/Component.h"

// メッシュを担当するコンポーネント
// モデルを持ち、持ち主の Transform をモデルに反映する
class Mesh : public Component
{
public:

	// コンストラクタ
	// gameObject : 持ち主の GameObject
	// src        : 使うモデル
	Mesh(GameObject& gameObject, ResourceManager::SRC src);

	// デストラクタ
	~Mesh(void) override;

	// ロード
	void Load(void) override;

	// 初期化
	void Init(void) override;

	// 更新（その時点の位置をモデルに反映する）
	void Update(void) override;

	// モデルのハンドル
	int GetHandle(void) const;

	// モデルを持っているか
	bool HasHandle(void) const;

private:

	// 使うモデル
	ResourceManager::SRC src_;

	// モデルのハンドル
	int handle_;

	// 持ち主の Transform をモデルに反映する
	void ApplyTransform(void);
};