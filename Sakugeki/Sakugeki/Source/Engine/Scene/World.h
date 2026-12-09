#pragma once
#include <memory>
#include <vector>

class GameObject;
class CollisionManager;

// ゲームの空間
class World
{
public:

	World(void);
	~World(void);

	// 中身ごとコピーされると困るのでコピー禁止
	World(const World&) = delete;
	World& operator=(const World&) = delete;

	// オブジェクトを作る
	GameObject& CreateObject(void);

	// オブジェクトを消す
	void Destroy(GameObject& object);

	// 全オブジェクトの素材の読み込みを発行
	void Load(void);

	// 全オブジェクトの初期化
	void Init(void);

	// 全オブジェクトの更新
	void Update(void);

	// 全オブジェクトの描画
	void Draw(void);

	// 全オブジェクトの後始末
	void Release(void);

	// この World の当たり判定を取得
	CollisionManager& GetCollisionManager(void);

private:

	// 当たり判定
	std::unique_ptr<CollisionManager> collisionMng_;

	// オブジェクト
	std::vector<std::unique_ptr<GameObject>> objects_;

	// 開始後に作られ、加わるのを待っているオブジェクト
	std::vector<std::unique_ptr<GameObject>> pendingObjects_;

	// 消す予約が入ったオブジェクト
	std::vector<GameObject*> destroyQueue_;

	// Init が始まったか
	bool isStarted_;

	// 予約されたオブジェクトを消す
	void DestroyQueuedObjects(void);

	// 待っているオブジェクトを準備して加える
	void AddPendingObjects(void);
};