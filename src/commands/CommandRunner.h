#pragma once
#include <vector>
#include <string>
#include <memory>
#include "ICommand.h"

class CommandRunner {
private:
	std::vector<std::unique_ptr<ICommand>> m_commands;
	std::size_t           m_current = 0;
	bool                  m_started = false;

	void init (const std::string& config);

public:
	CommandRunner();
	CommandRunner(const std::string& config);

	void update(float dt);
};