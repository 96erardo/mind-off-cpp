#include "SlideScript.h"

SlideScript::SlideScript(GameEngine* g, Entity* slide): CScript(g), m_slide(slide) {
	m_status = SlideStatus::Closed;
}

void SlideScript::update(float dt) {
	if (m_status == SlideStatus::Opening) {
		float dest = m_game->size().x - m_imgSize.size.x;
		float speed = m_imgSize.size.x / m_duration;

		m_slide->getComponent<CTransform>().pos.x = std::max<float>(
			m_slide->getComponent<CTransform>().pos.x - (dt * speed),
			dest
		);

		if (m_slide->getComponent<CTransform>().pos.x == dest) {
			m_status = SlideStatus::Open;
		}
	}
	else if (m_status == SlideStatus::Closing) {
		float dest = m_game->size().x;
		float speed = m_imgSize.size.x / m_duration;

		m_slide->getComponent<CTransform>().pos.x = std::min<float>(
			m_slide->getComponent<CTransform>().pos.x + (dt * speed),
			dest
		);

		if (m_slide->getComponent<CTransform>().pos.x == dest) {
			m_slide->setVisible(false);
			m_status = SlideStatus::Closed;
		}
	}
}

SlideStatus SlideScript::status () const {
	return m_status;
}

void SlideScript::open(const std::string& textureName, float duration) {
	if (m_status != SlideStatus::Open) {
		m_status = SlideStatus::Opening;
		m_duration = duration;

		m_slide->setVisible(true);
		m_slide->getComponent<CSprite>().setTexture(*m_game->assets().getTexture(textureName), true);

		const sf::IntRect& imgSize = m_slide->getComponent<CSprite>().getTextureRect();
		const sf::Vector2f& windowSize = m_game->size();
		
		m_slide->getComponent<CSprite>().setScale(
			sf::Vector2f(
				windowSize.y / imgSize.size.y,
				windowSize.y / imgSize.size.y
			)
		);

		m_imgSize = m_slide->getComponent<CSprite>().getGlobalBounds();

		m_slide->getComponent<CTransform>().pos = sf::Vector2f(
			windowSize.x,
			0
		);
	}
	else {
		m_duration = duration;

		m_slide->setVisible(true);
		m_slide->getComponent<CSprite>().setTexture(*m_game->assets().getTexture(textureName), true);

		const sf::IntRect& imgSize = m_slide->getComponent<CSprite>().getTextureRect();
		const sf::Vector2f& windowSize = m_game->size();

		m_slide->getComponent<CSprite>().setScale(
			sf::Vector2f(
				windowSize.y / imgSize.size.y,
				windowSize.y / imgSize.size.y
			)
		);

		m_imgSize = m_slide->getComponent<CSprite>().getGlobalBounds();

		m_slide->getComponent<CTransform>().pos = sf::Vector2f(
			windowSize.x - m_imgSize.size.x,
			0
		);
	}
}

void SlideScript::close(float duration) {
	if (m_status != SlideStatus::Closed) {
		m_status = SlideStatus::Closing;

		m_duration = duration;
	}
}