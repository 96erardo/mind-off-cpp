#include "Components.h"

CSprite::CSprite(const sf::Texture& texture, const sf::IntRect& rectangle) : m_sprite(texture, rectangle) {

}

void CSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(m_sprite, states);
}

void CSprite::setPosition(const sf::Vector2f& position) {
	m_sprite.setPosition(position);
}