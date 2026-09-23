#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>

class Animation {
    std::string  m_name = "none";
    sf::Sprite   m_sprite;
    size_t       m_frames = 0;
    size_t       m_frameCount = 0; // Total number of frames of animation
    size_t       m_currentFrame = 0; // The current frame of animation being played
    size_t       m_duration = 0; // The frame duration to nex animation
    sf::Vector2i m_size = { 0,0 };
    bool         m_endable = false;

public:
    Animation(const sf::Texture& t);
    Animation(const std::string& name, const sf::Texture& t);
    Animation(const std::string& name, const sf::Texture& t, size_t frameCount, size_t duration);

    void update();
    bool hasEnded() const;
    void setEndable();
    const std::string& getName() const;
    const sf::Vector2i& getSize() const;
    sf::Sprite& getSprite();
};