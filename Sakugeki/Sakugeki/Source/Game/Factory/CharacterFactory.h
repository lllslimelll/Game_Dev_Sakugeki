#pragma once

class World;
class GameObject;
class Camera;

// キャラクターを組み立てる
namespace CharacterFactory
{
	// プレイヤー
	// camera : 移動方向の基準にするカメラ
	GameObject& CreatePlayer(World& world, const Camera& camera);
}