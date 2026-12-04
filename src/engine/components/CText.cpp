#include "Components.h"

void CText::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(m_text, states);
}

void CText::setPosition(const sf::Vector2f& position) {
	m_text.setPosition(position);
}

void CText::setCharacterSize(unsigned int size) {
	m_text.setCharacterSize(size);
}

void CText::setLineSpacing(float factor) {
	m_text.setLineSpacing(factor);
}

void CText::setString(const sf::String& string) {
	m_text.setString(string);
}

void CText::setFillColor(const sf::Color& color) {
	m_text.setFillColor(color);
}
