#include "Components.h"

CSprite::CSprite(const sf::Texture& texture, const sf::IntRect& rectangle) : m_sprite(texture, rectangle) {

}

void CSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(m_sprite, states);
}

void CSprite::setPosition(const sf::Vector2f& position) {
	m_sprite.setPosition(position);
}

void CSprite::setScale(const sf::Vector2f& factor) {
	m_sprite.setScale(factor);
}

void CSprite::setTexture(const sf::Texture& texture, bool resetRect) {
	m_sprite.setTexture(texture, resetRect);
}

const sf::IntRect& CSprite::getTextureRect() const {
	return m_sprite.getTextureRect();
}

sf::FloatRect CSprite::getGlobalBounds() const {
	return m_sprite.getGlobalBounds();
}