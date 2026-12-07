#include <algorithm>
#include <cassert>
#include "Engine/Debug/DebugConfig.h"
#include "Engine/Debug/DebugDraw3D.h"
#include "Engine/Component/Collider/Collider.h"
#include "Engine/Component/Collider/CapsuleCollider.h"
#include "Engine/Component/Collider/MeshCollider.h"
#include "Engine/Component/Collider/CircleBoundaryCollider.h"
#include "Engine/Component/Collider/SphereCollider.h"
#include "Engine/Component/Collider/ContactPoint.h"
#include "Engine/Component/Collider/RaycastHit.h"
#include "Engine/Component/Collider/NarrowPhase.h"
#include "Engine/Component/Collider/CollisionManager.h"

namespace
{
	// Linecast のデバッグ表示
	constexpr unsigned int COLOR_RAY_MISS = 0x40ff40;		// 当たらなかった
	constexpr unsigned int COLOR_RAY_HIT = 0xff4040;		// 当たった点まで
	constexpr unsigned int COLOR_RAY_BLOCKED = 0x804040;	// 遮られた先
	constexpr unsigned int COLOR_RAY_NORMAL = 0xffff40;		// 当たった面の法線
	constexpr float RAY_POINT_SIZE = 5.0f;					// 当たった点の十字の大きさ
	constexpr float RAY_NORMAL_LENGTH = 30.0f;				// 法線の矢印の長さ
}

CollisionManager::CollisionManager(void)
	:
	colliders_(),
	layerMasks_()
{
	// 衝突表を初期化（すべてのレイヤー同士が衝突する）
	layerMasks_.fill(0xFFFFFFFFu);
}

CollisionManager::~CollisionManager(void)
{
}

void CollisionManager::Register(const Collider* collider)
{
	if (collider == nullptr) { return; }

	// 登録済みなら何もしない
	if (std::find(colliders_.begin(), colliders_.end(), collider) != colliders_.end()) { return; }

	// コライダーを追加
	colliders_.emplace_back(collider);
}

void CollisionManager::Unregister(const Collider* collider)
{
	// コライダーを削除
	colliders_.erase(
		std::remove(colliders_.begin(), colliders_.end(), collider),
		colliders_.end());
}

const std::vector<const Collider*>& CollisionManager::GetColliders(void) const
{
	return colliders_;
}

bool CollisionManager::ComputePenetration(const Collider& a, const Collider& b, ContactPoint& contactPoint) const
{
	using SHAPE = Collider::SHAPE;
	const SHAPE shapeA = a.GetShape();
	const SHAPE shapeB = b.GetShape();

	// 形状の組み合わせによって、当たり判定を行う
	if (shapeA == SHAPE::CAPSULE && shapeB == SHAPE::MESH)
	{
		return NarrowPhase::CapsuleVsMesh(
			static_cast<const CapsuleCollider&>(a), static_cast<const MeshCollider&>(b), contactPoint);
	}
	if (shapeA == SHAPE::CAPSULE && shapeB == SHAPE::CIRCLE_BOUNDARY)
	{
		return NarrowPhase::CapsuleVsBoundary(
			static_cast<const CapsuleCollider&>(a), static_cast<const CircleBoundaryCollider&>(b), contactPoint);
	}
	if (shapeA == SHAPE::SPHERE && shapeB == SHAPE::MESH)
	{
		return NarrowPhase::SphereVsMesh(
			static_cast<const SphereCollider&>(a), static_cast<const MeshCollider&>(b), contactPoint);
	}

	return false;
}

bool CollisionManager::Linecast(const Vector3& start, const Vector3& end, LayerMask layerMask, RaycastHit& hitResult, const GameObject* ignore) const
{
	bool isHit = false;

	for (const Collider* col : colliders_)
	{
		// 無効・対象外の Layer・無視する GameObject のコライダーは飛ばす
		if (!col->IsEnabled() ||
			(layerMask & (1u << col->GetLayer())) == 0 ||
			&col->GetGameObject() == ignore)
		{
			continue;
		}

		// 形状ごとの判定
		RaycastHit hit;
		bool isHitCol = false;
		switch (col->GetShape())
		{
		case Collider::SHAPE::MESH:
			isHitCol = NarrowPhase::LineVsMesh(start, end, static_cast<const MeshCollider&>(*col), hit);
			break;
		default:
			// 未対応の形状
			break;
		}

		// 一番近い当たりを残す
		if (isHitCol && (!isHit || hit.distance < hitResult.distance))
		{
			hitResult = hit;
			isHit = true;
		}
	}

	// デバッグ表示
#if USE_DEBUG_TOOLS
	AddDebugRay(start, end, isHit, hitResult);
#endif

	return isHit;
}

bool CollisionManager::Raycast(const Vector3& start, const Vector3& dir, float maxDistance, LayerMask layerMask, RaycastHit& hitResult, const GameObject* ignore) const
{
	// 終点に変換して、Linecast に任せる
	return Linecast(start, start + dir * maxDistance, layerMask, hitResult, ignore);
}

std::uint32_t CollisionManager::GetCollisionMask(int layer) const
{
	assert(0 <= layer && layer < MAX_LAYERS);
	return layerMasks_[layer];
}

void CollisionManager::SetLayerCollision(int a, int b, bool isCollide)
{
	assert(0 <= a && a < MAX_LAYERS && 0 <= b && b < MAX_LAYERS);

	LayerMask bitA = 1u << a;
	LayerMask bitB = 1u << b;

	// 衝突表を対象にする
	if (isCollide)
	{
		layerMasks_[a] |= bitB;
		layerMasks_[b] |= bitA;
	}
	else
	{
		layerMasks_[a] &= ~bitB;
		layerMasks_[b] &= ~bitA;
	}
}

void CollisionManager::AddDebugShapes(void) const
{
#if USE_DEBUG_TOOLS
	for (const Collider* collider : colliders_)
	{
		const int layer = collider->GetLayer();
		collider->AddDebugShape(DebugDraw3D::GetLayerColor(layer));
	}
#endif
}

bool CollisionManager::IsLayerCollide(int a, int b) const
{
	return (layerMasks_[a] & (1u << b)) != 0;
}

bool CollisionManager::CanCollide(const Collider& a, const Collider& b) const
{
	return IsLayerCollide(a.GetLayer(), b.GetLayer());
}

void CollisionManager::AddDebugRay(const Vector3& start, const Vector3& end, bool isHit, const RaycastHit& hit) const
{
	constexpr DebugDraw3D::CATEGORY RAY = DebugDraw3D::CATEGORY::RAY;

	if (!isHit)
	{
		DebugDraw3D::Line(start, end, COLOR_RAY_MISS, RAY);
		return;
	}

	// 当たった点まで、遮られた先、当たった点、法線
	DebugDraw3D::Line(start, hit.point, COLOR_RAY_HIT, RAY);
	DebugDraw3D::Line(hit.point, end, COLOR_RAY_BLOCKED, RAY);
	DebugDraw3D::Point(hit.point, RAY_POINT_SIZE, COLOR_RAY_HIT, RAY);
	DebugDraw3D::Arrow(hit.point, hit.point + hit.normal * RAY_NORMAL_LENGTH, COLOR_RAY_NORMAL, RAY);
}
