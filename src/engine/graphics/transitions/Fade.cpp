#include <numbers>
#include "Fade.h"

Fade::Fade(float duration) : m_duration(duration) {}

void Fade::update(float dt) {
	const double pi = std::acos(-1.0);

	m_elapsed += dt;
	m_progress = std::clamp(m_elapsed/m_duration, 0.0f, 1.0f);
	
	m_opacity = 255 * ((1 - std::cos(m_progress * (2 * pi))) / 2);

	std::cout << m_elapsed << " " << m_progress << std::endl;

	if (m_progress >= 1) {
		end();
	}
}

void Fade::render(sf::RenderWindow& window) {
	sf::RenderTexture& currentFrame = m_progress <= 0.5 ? m_firstFrame : m_lastFrame;
	sf::Vector2u size = window.getSize();

	m_rect.setSize(sf::Vector2f(size.x, size.y));
	m_rect.setPosition({ 0.0f, 0.0f });
	m_rect.setFillColor(sf::Color(0, 0, 0, m_opacity));
	
	window.draw(sf::Sprite(currentFrame.getTexture()));
	window.draw(m_rect);
}