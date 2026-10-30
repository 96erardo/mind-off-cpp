#include "Components.h"

CAnimSprite::CAnimSprite(const sf::Texture& texture, int gridSize, int cols, int rows) :
	m_sprite(texture),
	m_gridSize(gridSize),
	m_cols(cols),
	m_rows(rows) {

}

void CAnimSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(m_sprite, states);
}

void CAnimSprite::setPosition(const sf::Vector2f& position) {
	m_sprite.setPosition(position);
}

void CAnimSprite::addFrameToAnimation(const std::string& name, int item) {
	if (m_animations.find(name) == m_animations.end()) {
		m_animations.insert_or_assign(name, std::vector<int>{ item });
	}
	else {
		m_animations.at(name).push_back(item);
	}
}