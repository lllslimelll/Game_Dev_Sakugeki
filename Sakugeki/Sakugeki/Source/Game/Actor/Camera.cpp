#include <algorithm>
#include <DxLib.h>
#include <EffekseerForDXLib.h>
#include "../../Engine/Input/Input.h"
#include "../../Engine/Scene/SceneManager.h"
#include "../../Engine/Common/Transform.h"
#include "../../Engine/Math/UtilityMath.h"
#include "../../Engine/GameObject/GameObject.h"
#include "../../Engine/Component/Collider/SphereCollider.h"
#include "../../Engine/Component/Collider/CollisionManager.h"
#include "../../Engine/Component/Collider/ContactPoint.h"
#include "../../Engine/Component/Collider/RaycastHit.h"
#include "../../Engine/Core/Application.h"
#include "../../Engine/Debug/DebugSystem.h"
#include "Camera.h"

Camera::Camera(GameObject& gameObject, const CollisionManager& collisionMng, const SphereCollider& sphereCollider)
	:
	Component(gameObject),
	collisionMng_(collisionMng),
	sphereCollider_(sphereCollider),
	followTransform_(nullptr),
	mode_(MODE::NONE),
	angles_(Vector3::ZERO),
	rotY_(Quaternion::IDENTITY),
	targetPos_(Vector3::ZERO)
{
}

Camera::~Camera(void)
{
}

void Camera::Init(void)
{
	ChangeMode(MODE::FIXED_POINT);
}

void Camera::LateUpdate(void)
{
	switch (mode_)
	{
	case MODE::FOLLOW: UpdateFollow(); break;
	default: break;   // FIXED_POINT は何もしない
	}
}

void Camera::SetBeforeDraw(void)
{
	const Transform& transform = GetTransform();

	// クリップ距離を設定する(SetDrawScreenでリセットされる)
	SetCameraNearFar(VIEW_NEAR, VIEW_FAR);

	SetCameraPositionAndTargetAndUpVec(
		transform.pos.ToVECTOR(), targetPos_.ToVECTOR(), transform.quaRot.GetUp().ToVECTOR());

	// DXライブラリのカメラとEffekseerのカメラを同期する。
	Effekseer_Sync3DSetting();
}

const Vector3& Camera::GetPos(void) const
{
	return GetTransform().pos;
}

const Vector3& Camera::GetAngles(void) const
{
	return angles_;
}

const Quaternion& Camera::GetQuaRot(void) const
{
	return GetTransform().quaRot;
}

const Quaternion& Camera::GetQuaRotY(void) const
{
	return rotY_;
}

const Vector3& Camera::GetTargetPos(void) const
{
	return targetPos_;
}

Vector3 Camera::GetForward(void) const
{
	return (targetPos_ - GetTransform().pos).Normalized();
}

void Camera::ChangeMode(MODE mode)
{
	SetDefault();
	mode_ = mode;
}

void Camera::SetFollow(const Transform* follow)
{
	followTransform_ = follow;
}

void Camera::SetDefault(void)
{
	Transform& transform = GetTransform();

	transform.pos = DERFAULT_POS;
	transform.quaRot = Quaternion::IDENTITY;
	angles_ = DERFAULT_ANGLES;
	targetPos_ = Vector3::ZERO;
}

void Camera::UpdateFollow(void)
{
	ProcessRot(true);
	SyncFollow();
	Collision();
}

void Camera::SyncFollow(void)
{
	Transform& transform = GetTransform();

	// 同期先の位置
	const Vector3 pos = followTransform_->pos;

	// Y軸
	rotY_ = Quaternion::AngleAxis(angles_.y, Vector3::DIR_UP);

	// Y軸 + X軸
	transform.quaRot = rotY_ * Quaternion::AngleAxis(angles_.x, Vector3::DIR_RIGHT);

	// 注視点
	targetPos_ = pos + transform.quaRot.Rotate(FOLLOW_TARGET_LOCAL_POS);

	// カメラ位置
	transform.pos = pos + transform.quaRot.Rotate(FOLLOW_CAMERA_LOCAL_POS);
}

void Camera::ProcessRot(bool isLimit)
{
	// 回転量
	Vector2 rot = GetRotMouse() + GetRotPad();

	angles_.y += rot.x;
	angles_.x += rot.y;

	// 角度制限（上下を見すぎないようにする）
	if (isLimit)
	{
		angles_.x = std::clamp(angles_.x, -LIMIT_X_DW_RAD, LIMIT_X_UP_RAD);
	}
}

void Camera::Collision(void)
{
	Transform& transform = GetTransform();

	// レイの始点（追従対象の目の高さ）
	const Vector3 start = followTransform_->pos + Vector3(0.0f, FOLLOW_EYE_HEIGHT, 0.0f);

	// カメラの体（球）と同じ相手に、視線も遮られる
	const CollisionManager::LayerMask mask =
		collisionMng_.GetCollisionMask(sphereCollider_.GetLayer());

	// プレイヤーとカメラの間を遮るもののうち、一番プレイヤーに近いもの
	RaycastHit hit;
	if (collisionMng_.Linecast(start, transform.pos, mask, hit, &gameObject_))
	{
		// カメラ位置から注視点への方向
		const Vector3 dirToTarget = (targetPos_ - transform.pos).Normalized();

		// 衝突点の少し手前にカメラを置く
		transform.pos = hit.point + (dirToTarget * COLLISION_BACK_DIS);
	}

	// めり込みの解消（球）
	ResolvePenetration();
}

void Camera::ResolvePenetration(void)
{
	Transform& transform = GetTransform();

	for (int i = 0; i < MAX_RESOLVE_ITERATIONS; i++)
	{
		bool isHitAny = false;

		for (const Collider* hitCol : collisionMng_.GetColliders())
		{
			// コライダーが無効・自分のコライダー・当たらないレイヤーなら無視する
			if (!hitCol->IsEnabled() ||
				&hitCol->GetGameObject() == &gameObject_ ||
				!collisionMng_.CanCollide(sphereCollider_, *hitCol))
			{
				continue;
			}

			// 検出
			ContactPoint contactPoint;
			if (!collisionMng_.ComputePenetration(sphereCollider_, *hitCol, contactPoint)) { continue; }

			// めり込んだ分だけ押し戻す
			transform.pos += contactPoint.normal * contactPoint.depth;
			isHitAny = true;
		}

		// どれにも当たらなくなったら終了
		if (!isHitAny) { break; }
	}
}

Vector2 Camera::GetRotMouse(void)
{
	// デバッグ画面を開いている間は、マウスを ImGui に使わせる（カーソルを中心に戻さない）
	if (Application::GetInstance().GetDebugSystem().IsUsingMouse())
	{
		return Vector2(0.0f, 0.0f);
	}

	int screenW = 0, screenH = 0;
	GetDrawScreenSize(&screenW, &screenH);
	Vector2 center(screenW / 2.0f, screenH / 2.0f);

	// 画面中心からの移動量
	Vector2 delta = Input::GetInstance().GetMousePos() - center;

	// マウスカーソルを画面の中心に戻す
	SetMousePoint(static_cast<int>(center.x), static_cast<int>(center.y));

	// 回転量
	return delta * MOUSE_SENSITIVITY;
}

Vector2 Camera::GetRotPad(void)
{
	// スティックの入力方向
	Vector2 stick = Input::GetInstance().GetRightStickDirection();

	// 1フレームの回転量（rad）
	float rotPow = UtilityMath::DegToRadF(PAD_ROT_SPEED_DEG) * SceneManager::GetInstance().GetDeltaTime();

	// 回転量
	return Vector2(stick.x, -stick.y) * rotPow;
}