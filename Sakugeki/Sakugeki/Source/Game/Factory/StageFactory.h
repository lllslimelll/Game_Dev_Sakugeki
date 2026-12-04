#pragma once

class World;
class GameObject;

// ステージを生成
namespace StageFactory
{
	// 地面
	GameObject& CreateGround(World& world);

	// 木
	GameObject& CreateTree(World& world);
}