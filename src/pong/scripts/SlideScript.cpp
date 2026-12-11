#include "SlideScript.h"

SlideScript::SlideScript(GameEngine* game, Entity* entity): CScript(game, entity) {
	m_status = SlideStatus::Closed;
}

void SlideScript::update(float dt) {
	if (m_status == SlideStatus::Opening) {
		float dest = m_game->size().x - m_imgSize.size.x;
		float speed = m_imgSize.size.x / m_duration;

		getComponent<CTransform>().pos.x = std::max<float>(
			getComponent<CTransform>().pos.x - (dt * speed),
			dest
		);

		if (getComponent<CTransform>().pos.x == dest) {
			m_status = SlideStatus::Open;
		}
	}
	else if (m_status == SlideStatus::Closing) {
		float dest = m_game->size().x;
		float speed = m_imgSize.size.x / m_duration;

		getComponent<CTransform>().pos.x = std::min<float>(
			getComponent<CTransform>().pos.x + (dt * speed),
			dest
		);

		if (getComponent<CTransform>().pos.x == dest) {
			setVisible(false);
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

		setVisible(true);
		getComponent<CSprite>().setTexture(*m_game->assets().getTexture(textureName), true);

		const sf::IntRect& imgSize = getComponent<CSprite>().getTextureRect();
		const sf::Vector2f& windowSize = m_game->size();
		
		getComponent<CSprite>().setScale(
			sf::Vector2f(
				windowSize.y / imgSize.size.y,
				windowSize.y / imgSize.size.y
			)
		);

		m_imgSize = getComponent<CSprite>().getGlobalBounds();

		getComponent<CTransform>().pos = sf::Vector2f(
			windowSize.x,
			0
		);
	}
	else {
		m_duration = duration;

		setVisible(true);
		getComponent<CSprite>().setTexture(*m_game->assets().getTexture(textureName), true);

		const sf::IntRect& imgSize = getComponent<CSprite>().getTextureRect();
		const sf::Vector2f& windowSize = m_game->size();

		getComponent<CSprite>().setScale(
			sf::Vector2f(
				windowSize.y / imgSize.size.y,
				windowSize.y / imgSize.size.y
			)
		);

		m_imgSize = getComponent<CSprite>().getGlobalBounds();

		getComponent<CTransform>().pos = sf::Vector2f(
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