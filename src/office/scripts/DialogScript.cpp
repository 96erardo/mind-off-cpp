#include "DialogScript.h"

DialogScript::DialogScript(GameEngine* g, Entity* dialog) : CScript(g, dialog) {}

void DialogScript::update(float dt) {

}

void DialogScript::talk(const std::string& name, const std::string& text) {
	children("TitleBox")->children("TitleText")->getComponent<CText>().setString(name);
	children("ContentBox")->children("ContentText")->getComponent<CText>().setString(text);
}