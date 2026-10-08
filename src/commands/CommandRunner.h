#pragma once
#include <vector>
#include <string>
#include <memory>
#include "engine/Scene.h"
#include "ICommand.h"

class CommandRunner {
private:
	std::vector<std::unique_ptr<ICommand>> m_commands;
	std::size_t                            m_current = 0;
	bool                                   m_started = false;
	Scene*                                 m_scene;

	void init (const std::string& config);

public:
	CommandRunner();
	CommandRunner(Scene* s, const std::string& config);

	void update(float dt);
};