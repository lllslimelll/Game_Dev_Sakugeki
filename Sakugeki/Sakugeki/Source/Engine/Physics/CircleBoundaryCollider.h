#pragma once
#include <DxLib.h>
#include "Engine/GameObject/Transform.h"
#include "Engine/Physics/Collider.h"

// 円周の境界コライダ
class CircleBoundaryCollider : public Collider
{
public:

	CircleBoundaryCollider(
		GameObject& gameObject, CollisionManager& collisionMng, int layer, float radius);
	~CircleBoundaryCollider(void) override;

	// 制限半径
	float GetRadius(void) const;

	void AddDebugShape(unsigned int color) const override;

private:

	// 制限半径
	float radius_;
};