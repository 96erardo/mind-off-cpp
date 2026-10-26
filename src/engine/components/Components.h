#pragma once
#include <optional>
#include <SFML/Graphics.hpp>
#include "engine/graphics/Animation.h"
#include "engine/graphics/Text.h"

class GameEngine;

class Component {
public:
    bool has = false;

    virtual ~Component() = default;
};

class CTransform : public Component {
public:
    sf::Vector2f  pos = { 0,0 };
    sf::Vector2f  prevPos = { 0,0 };
    sf::Vector2f  vel = { 0,0 };
    sf::Vector2f  scale = { 1,1 };
    int           angle = 0;

    CTransform() {};
    CTransform(const sf::Vector2f& p, const sf::Vector2f& v, int a) :
        pos(p),
        prevPos(p.x, p.y),
        vel(v),
        angle(a)
    {
    };
};

class CDrawable : public Component, public sf::Drawable, public sf::Transformable {
};

class CText2 : public CDrawable {
private:
    sf::Text m_text;

public:
    CText2(const sf::Font& font) : m_text(font) {};

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void setPosition(const sf::Vector2f& position);
    void setCharacterSize(unsigned int size);
    void setString(const sf::String& string);
    void setFillColor(const sf::Color& color);
};

class CText : public Component {
private:
    Text m_text;

public:

    CText() : m_text(sf::Font()) {};
    CText(const sf::Font& font) : m_text(font) {}

    sf::Text& text() { return m_text.text; }
};

class CScript : public Component {
protected:
    GameEngine* m_game = nullptr;

public:
    explicit CScript(GameEngine* g) : m_game(g) {}

    virtual ~CScript() = default;

    virtual void update(float dt) = 0;

protected:
    GameEngine* game() const { return m_game; }
};

class CTileMap : public Component, public sf::Drawable, public sf::Transformable {
public:
    CTileMap() {};

    bool load(const sf::Texture& texture, sf::Vector2u tileSize, const int* tiles, unsigned int width, unsigned int height);

private:
    sf::Texture     m_tileset;
    sf::VertexArray m_vertices;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

class CGravity : public Component {
public:
    float value = 0;

    CGravity() {};
    CGravity(float v) : value(v) {};
};

class CLifespan : public Component {
public:
    size_t value = 0;

    CLifespan() {};
    CLifespan(size_t v) : value(v) {};
};

class CBoundingBox : public Component {
public:
    sf::Vector2u        size = { 0,0 };
    sf::Vector2u        halfSize = { 0,0 };
    bool                active = true;
    float               angle = 0;
    std::vector<int>    height;
    std::vector<int>    width;

    CBoundingBox() {};
    CBoundingBox(float x, float y) :
        size(x, y),
        halfSize(x / 2, y / 2) {
    };
};

class CInput : public Component {
public:
    bool left = false;
    bool right = false;
    bool jump = false;

    CInput() {};
};

class CAnimation : public Component {
public:
    Animation animation;

    CAnimation() : animation(Animation(sf::Texture())) {};
    CAnimation(Animation& a) : animation(a) {};
};

class CState : public Component {
public:
    std::string state = "none";

    CState() {}
    CState(const std::string& s) : state(s) {};
};
