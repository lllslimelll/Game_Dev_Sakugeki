#pragma once

class World;
class Camera;

// カメラを生成
namespace CameraFactory
{
	// プレイヤーを追うメインカメラを作り、World に入れる
	Camera& CreateMainCamera(World& world);
}