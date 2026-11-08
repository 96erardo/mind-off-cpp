#include "DialogScript.h"

DialogScript::DialogScript(GameEngine* g, Entity* dialog) : CScript(g), m_dialog(dialog) {}

void DialogScript::update(float dt) {

}

void DialogScript::talk(const std::string& name, const std::string& text) {
	m_dialog->children("TitleBox")->children("TitleText")->getComponent<CText>().setString(name);
	m_dialog->children("ContentBox")->children("ContentText")->getComponent<CText>().setString(text);
}