#pragma once
#include <memory>
#include "../../Engine/Scene/SceneBase.h"

class PauseScene : public SceneBase
{
public:

	PauseScene();
	~PauseScene() override;

	void Init() override;
	void Update() override;
	void Draw() override;

private:

	void UpdateMenu(void);
	void DrawMenu(void);
};