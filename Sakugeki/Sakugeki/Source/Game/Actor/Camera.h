#pragma once
#include <DxLib.h>
#include "../../Engine/Math/Vector2.h"
#include "../../Engine/Math/Vector3.h"
#include "../../Engine/Math/Quaternion.h"
#include "../../Engine/Component/Component.h"

class Transform;
class SphereCollider;
class CollisionManager;

// カメラ
class Camera : public Component
{
public:

	// カメラの初期座標
	static inline Vector3 DERFAULT_POS = { 0.0f, 0.0f, -500.0f };

	// カメラの初期角度
	static inline Vector3 DERFAULT_ANGLES = Vector3::ZERO;

	// パッドでの回転速度（度/秒）
	static constexpr float PAD_ROT_SPEED_DEG = 120.0f;
	// マウスの回転感度（rad/ピクセル）
	static constexpr float MOUSE_SENSITIVITY = 0.0006f;

	// カメラのクリップ範囲
	static constexpr float VIEW_NEAR = 10.0f;
	static constexpr float VIEW_FAR = 20000.0f;

	// 追従位置からカメラ位置までの相対座標
	static inline Vector3 FOLLOW_CAMERA_LOCAL_POS = { 0.0f, 200.0f, -300.0f };

	// 追従位置から注視点までの相対座標
	static inline Vector3 FOLLOW_TARGET_LOCAL_POS = { 0.0f, 0.0f, 0.0f };

	// カメラのX回転上限度角
	static constexpr float LIMIT_X_UP_RAD = 40.0f * (DX_PI_F / 180.0f);
	static constexpr float LIMIT_X_DW_RAD = 100.0f * (DX_PI_F / 180.0f);

	// カメラモード
	enum class MODE
	{
		NONE,
		FIXED_POINT,
		FOLLOW,
	};

	// gameObject     : 持ち主の GameObject
	// collisionMng   : 視線を遮るものとめり込みを調べる先
	// sphereCollider : カメラの体（めり込みの判定に使う）
	Camera(GameObject& gameObject, const CollisionManager& collisionMng, const SphereCollider& sphereCollider);

	~Camera(void) override;

	// 初期化
	void Init(void) override;

	// 後更新
	void LateUpdate(void) override;

	// 描画前のカメラ設定
	void SetBeforeDraw(void);

	// 座標の取得
	const Vector3& GetPos(void) const;

	// 角度の取得
	const Vector3& GetAngles(void) const;
	const Quaternion& GetQuaRot(void) const;

	// Y軸のみのカメラ角度
	const Quaternion& GetQuaRotY(void) const;

	// 注視点の取得
	const Vector3& GetTargetPos(void) const;

	// カメラの前方方向
	Vector3 GetForward(void) const;

	// カメラモードの変更
	void ChangeMode(MODE mode);

	// 追従対象の設定
	void SetFollow(const Transform* follow);

private:

	// 追従対象の目線の高さ
	static constexpr float FOLLOW_EYE_HEIGHT = 100.0f;

	// めり込みの押し戻しを繰り返す最大回数
	static constexpr int MAX_RESOLVE_ITERATIONS = 4;

	// 衝突時の押し戻し量
	static constexpr float COLLISION_BACK_DIS = 2.0f;

	const CollisionManager& collisionMng_;
	const SphereCollider& sphereCollider_;

	// カメラが追従対象とするTransform
	const Transform* followTransform_;

	// カメラモード
	MODE mode_;

	// カメラ角度(rad)
	Vector3 angles_;

	// カメラ角度(Y軸のみ)
	Quaternion rotY_;

	// 注視点
	Vector3 targetPos_;

	// カメラを初期位置に戻す
	void SetDefault(void);

	// 追従モードの更新
	void UpdateFollow(void);

	// 追従対象との位置同期を取る
	void SyncFollow(void);

	// カメラ操作
	void ProcessRot(bool isLimit);

	// カメラ回転量(マウス)
	Vector2 GetRotMouse(void);
	// カメラ回転量(ゲームパッド)
	Vector2 GetRotPad(void);

	// 衝突判定
	void Collision(void);

	// カメラの球を、めり込んだメッシュから押し出す
	void ResolvePenetration(void);
};