#include "Components.h"

CRectangle::CRectangle (sf::Vector2f size): m_rect(size) {}

void CRectangle::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(m_rect, states);
}

void CRectangle::setPosition(const sf::Vector2f& position) {
	m_rect.setPosition(position);
}

void CRectangle::setFillColor(const sf::Color& color) {
	m_rect.setFillColor(color);
}

sf::FloatRect CRectangle::getLocalBounds() const {
	return m_rect.getLocalBounds();
}