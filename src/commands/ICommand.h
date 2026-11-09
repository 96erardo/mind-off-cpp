#pragma once
#include "engine/Scene.h"

enum class CommandStatus {
	Running,
	Finished,
	Failed,
};

class ICommand {
protected:
	Scene* m_scene;
public:
	ICommand(Scene* scene);

	virtual ~ICommand() = default;

	virtual void start() = 0;
	virtual CommandStatus update(float dt) = 0;
};