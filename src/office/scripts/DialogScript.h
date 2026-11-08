#pragma once
#include "engine/Entity.h"
#include "engine/components/Components.h"

class DialogScript : public CScript {
	Entity* m_dialog;
public:
	DialogScript(GameEngine* g, Entity* dialog);

	void update(float dt) override;

	void talk(const std::string& name, const std::string& text);
};