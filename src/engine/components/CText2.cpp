#include "Components.h"

void CText2::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(m_text, states);
}

void CText2::setPosition(const sf::Vector2f& position) {
	m_text.setPosition(position);
}

void CText2::setCharacterSize(unsigned int size) {
	m_text.setCharacterSize(size);
}

void CText2::setString(const sf::String& string) {
	m_text.setString(string);
}

void CText2::setFillColor(const sf::Color& color) {
	m_text.setFillColor(color);
}