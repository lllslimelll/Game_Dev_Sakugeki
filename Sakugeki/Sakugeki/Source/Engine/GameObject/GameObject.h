#pragma once
#include <vector>
#include <memory>
#include <type_traits>
#include <utility>
#include "Engine/GameObject/Transform.h"
#include "Engine/GameObject/Component.h"

class World;

class GameObject final
{

public:

	// コンストラクタ
	explicit GameObject(World& world);

	// デストラクタ
	~GameObject();

	// ロード
	void Load(void);

	// 初期化
	void Init(void);

	// 更新
	void Update(void);
	// 後更新
	void LateUpdate(void);

	// 描画
	void Draw(void);

	// 解放
	void Release(void);

	// コンポーネントを追加する
	template <class T, class... Args>
	T* AddComponent(Args&&... args)
	{
		static_assert(std::is_base_of_v<Component, T>, "T は Component を継承している必要があります");

		auto component = std::make_unique<T>(*this, std::forward<Args>(args)...);
		T* ret = component.get();
		components_.emplace_back(std::move(component));
		return ret;
	}

	// コンポーネントを取得する
	template <class T>
	T* GetComponent(void)
	{
		static_assert(std::is_base_of_v<Component, T>, "T は Component を継承している必要があります");

		for (auto& component : components_)
		{
			if (T* ret = dynamic_cast<T*>(component.get()))
			{
				return ret;
			}
		}
		return nullptr;
	}

	// 大きさ、回転、座標等の取得
	const Transform& GetTransform() const;
	Transform& GetTransform();
	// 属している World

	World& GetWorld(void);

private:

	// 属している World
	World& world_;

	// 大きさ、回転、座標
	Transform transform_;

	// 所有しているコンポーネント
	std::vector<std::unique_ptr<Component>> components_;
};
