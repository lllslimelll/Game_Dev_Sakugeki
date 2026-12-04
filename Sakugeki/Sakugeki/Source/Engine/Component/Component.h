#pragma once

class GameObject;
class Transform;

// コンポーネントの基底クラス
class Component
{
public:

	// コンストラクタ
	// owner : 持ち主の GameObject
	explicit Component(GameObject& gameObject);

	// デストラクタ
	virtual ~Component(void);

	// コピー禁止（持ち主への参照を持つため）
	Component(const Component&) = delete;
	Component& operator=(const Component&) = delete;

	// ロード
	virtual void Load();

	// 初期化
	virtual void Init();

	// 更新
	virtual void Update();
	// 後更新
	virtual void LateUpdate();

	// 描画
	virtual void Draw();

	// 解放
	virtual void Release();

	// 持ち主の GameObject を取得
	GameObject& GetGameObject();
	const GameObject& GetGameObject() const;

	// 持ち主の Transform を取得
	Transform& GetTransform();
	const Transform& GetTransform() const;

	// 有効・無効の設定
	void SetEnabled(bool isEnabled);

	// 有効か
	bool IsEnabled() const;

protected:

	// 持ち主の GameObject
	GameObject& gameObject_;

private:

	// 有効か
	bool isEnabled_;
};