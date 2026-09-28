#pragma once

enum class CommandStatus {
	Running,
	Finished,
	Failed,
};

class ICommand {
public:
	virtual ~ICommand() = default;

	virtual void start() = 0;
	virtual CommandStatus update(float dt) = 0;
};