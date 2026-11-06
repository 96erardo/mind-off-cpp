#include "Components.h"

CAnimSprite::CAnimSprite(const sf::Texture& texture, int gridSize, int cols, int rows, size_t duration, const AnimMap animations) :
	m_sprite(texture),
	m_gridSize(gridSize),
	m_cols(cols),
	m_rows(rows),
	m_duration(duration),
	m_animations(animations) {
	
	m_currentAnim = m_animations.begin()->first;
	m_currentRect = calcFrameRect(m_animations.begin()->second[0]);
	m_sprite.setTextureRect(m_currentRect);
}

void CAnimSprite::start(const std::string& name) {
	if (m_running == false || m_currentAnim != name) {
		m_currentAnim = name;
		m_currentRect = calcFrameRect(m_animations.at(name)[0]);
		m_sprite.setTextureRect(m_currentRect);

		m_frameCount = 0;
		m_animIndex = 0;
		m_running = true;
	}
}

void CAnimSprite::stop() {
	m_currentRect = calcFrameRect(m_animations.at(m_currentAnim)[0]);
	m_sprite.setTextureRect(m_currentRect);

	m_frameCount = 0;
	m_animIndex = 0;
	m_running = false;
}

void CAnimSprite::set(const std::string& name) {
	m_currentAnim = name;
	m_currentRect = calcFrameRect(m_animations.at(name)[0]);
	m_sprite.setTextureRect(m_currentRect);

	m_frameCount = 0;
	m_animIndex = 0;
	m_running = false;
}

void CAnimSprite::update() {
	if (m_running) {
		m_frameCount++;

		if (m_frameCount == m_duration) {
			auto& indexes = m_animations.at(m_currentAnim);

			m_animIndex = (m_animIndex + 1) % indexes.size();
			m_currentRect = calcFrameRect(indexes[m_animIndex]);
			m_sprite.setTextureRect(m_currentRect);
			m_frameCount = 0;
		}
	}
}

sf::IntRect CAnimSprite::calcFrameRect(int index) const {
	int x = (index % m_cols) * m_gridSize;
	int y = std::floor(index / m_rows) * m_gridSize;

	return sf::IntRect(sf::Vector2i(x, y), sf::Vector2i(m_gridSize, m_gridSize));
}

void CAnimSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(m_sprite, states);
}

void CAnimSprite::setPosition(const sf::Vector2f& position) {
	m_sprite.setPosition(position);
}

void CAnimSprite::setAnimation(const std::string& name, std::vector<int>&& frames) {
	m_animations.insert_or_assign(name, std::move(frames));
}