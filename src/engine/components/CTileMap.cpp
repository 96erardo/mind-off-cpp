#pragma once
#include "Components.h"

bool CTileMap::load(const sf::Texture& texture, sf::Vector2u tileSize, const int* tiles, unsigned int width, unsigned int height) {
    m_tileset = texture;
    m_vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
    m_vertices.resize(width * height * 6);

    // populate the vertex array, with one quad per tile
    for (unsigned int i = 0; i < width; ++i)
        for (unsigned int j = 0; j < height; ++j)
        {
            // get the current tile number
            int tileNumber = tiles[i + j * width];

            // find its position in the tileset texture
            int tu = tileNumber % (m_tileset.getSize().x / tileSize.x);
            int tv = tileNumber / (m_tileset.getSize().x / tileSize.x);

            // get a pointer to the current tile's quad
            sf::Vertex* tri = &m_vertices[(i + j * width) * 6];

            // define its 4 corners
            tri[0].position = sf::Vector2f(i * tileSize.x, j * tileSize.y);
            tri[1].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
            tri[2].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);
            
            tri[3].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);
            tri[4].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
            tri[5].position = sf::Vector2f((i + 1) * tileSize.x, (j + 1) * tileSize.y);

            // define its 4 texture coordinates
            tri[0].texCoords = sf::Vector2f(tu * tileSize.x, tv * tileSize.y);
            tri[1].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
            tri[2].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);

            tri[3].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
            tri[4].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
            tri[5].texCoords = sf::Vector2f((tu + 1) * tileSize.x, (tv + 1) * tileSize.y);
        }

    return true;
}

void CTileMap::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    // apply the entity's transform -- combine it with the one that was passed by the caller
    states.transform *= getTransform(); // getTransform() is defined by sf::Transformable

    // apply the texture
    states.texture = &m_tileset;

    // you may also override states.shader or states.blendMode if you want

    // draw the vertex array
    target.draw(m_vertices, states);
}