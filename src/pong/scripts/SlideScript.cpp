#include "SlideScript.h"

SlideScript::SlideScript(GameEngine* g, Entity* slide): CScript(g), m_slide(slide) {
	m_status = SlideStatus::Closed;
}

void SlideScript::update(float dt) {

}

void SlideScript::open() {
	// if (m_status != SlideStatus::Open) {
		m_status = SlideStatus::Opening;

		m_slide->setVisible(true);

		const sf::IntRect& imgSize = m_slide->getComponent<CSprite>().getTextureRect();
		const sf::Vector2f& windowSize = m_game->size();
		
		m_slide->getComponent<CSprite>().setScale(
			sf::Vector2f(
				windowSize.y / imgSize.size.y,
				windowSize.y / imgSize.size.y
			)
		);

		const sf::FloatRect size = m_slide->getComponent<CSprite>().getGlobalBounds();

		m_slide->getComponent<CTransform>().pos = sf::Vector2f(
			windowSize.x - size.size.x,
			0
		);
	// }
}

void SlideScript::close() {
	if (m_status != SlideStatus::Closed) {
		m_status = SlideStatus::Closing;

		m_slide->setVisible(false);
	}
}