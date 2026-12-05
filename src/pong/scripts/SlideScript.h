#pragma once
#include "engine/Entity.h"
#include "engine/GameEngine.h"
#include "engine/components/Components.h"

enum class SlideStatus {
	Opening,
	Closing,
	Closed,
	Open
};

class SlideScript : public CScript {
	Entity*     m_slide;
	SlideStatus m_status;
public:
	SlideScript(GameEngine* g, Entity* slide);

	SlideStatus status() const;

	void update(float dt) override;

	void open();
	void close();
};