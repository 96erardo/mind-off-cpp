#pragma once
#include <map>
#include <optional>
#include <SFML/Graphics.hpp>
#include "engine/graphics/Animation.h"

class GameEngine;
class Entity;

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

class CBoundingBox : public Component {
public:
    sf::Vector2f size     = { 0,0 };
    sf::Vector2f halfSize = { 0,0 };
    bool         fixed;
    bool         area;

    CBoundingBox (float width, float height, bool f = false, bool a = false): size(width, height), halfSize(width / 2, height / 2), fixed(f), area(a) {}
};

class CDrawable : public Component, public sf::Drawable, public sf::Transformable {
public:
    virtual ~CDrawable() = default;
    
    virtual void setPosition(const sf::Vector2f& position) {
        sf::Transformable::setPosition(position);
    }
};

class CRectangle : public CDrawable {
private:
    sf::RectangleShape m_rect;

public:
    CRectangle(sf::Vector2f size);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void setPosition(const sf::Vector2f& position);
    void setFillColor(const sf::Color& color);

    sf::FloatRect getLocalBounds() const;
};

class CText : public CDrawable {
private:
    sf::Text m_text;

public:
    CText(const sf::Font& font) : m_text(font) {};

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void setPosition(const sf::Vector2f& position);
    void setCharacterSize(unsigned int size);
    void setLineSpacing(float factor);
    void setString(const sf::String& string);
    void setFillColor(const sf::Color& color);
};

class CSprite : public CDrawable {
private:
    sf::Sprite m_sprite;
public:
    CSprite(const sf::Texture& texture, const sf::IntRect& rect);


    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void setPosition(const sf::Vector2f& position);
    void setScale(const sf::Vector2f& factor);
    void setTexture(const sf::Texture& texture, bool resetRect = false);

    const sf::IntRect&   getTextureRect() const;
    sf::FloatRect        getGlobalBounds() const;
};

typedef std::map<std::string, std::vector<int>> AnimMap;

class CAnimSprite : public CDrawable {
private:
    sf::Sprite  m_sprite;
    sf::IntRect m_currentRect;
    std::string m_currentAnim;
    int         m_animIndex = 0;
    AnimMap     m_animations;
    size_t      m_duration;
    size_t      m_frameCount = 0;
    int         m_gridSize;
    int         m_cols;
    int         m_rows;
    bool        m_running = false;

    sf::IntRect calcFrameRect (int index) const;

public:
    CAnimSprite(const sf::Texture& texture, int gridSize, int cols, int rows, size_t duration, const AnimMap m_animations);

    void start(const std::string& name);

    void stop();

    void set(const std::string& name);

    void update();

    void setPosition(const sf::Vector2f& position);

    void setAnimation(const std::string& name, std::vector<int>&& frames);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

class CTileMap : public CDrawable {
public:
    CTileMap() {};

    bool load(const sf::Texture& texture, sf::Vector2u tileSize, const int* tiles, unsigned int width, unsigned int height);

private:
    sf::Texture     m_tileset;
    sf::VertexArray m_vertices;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

class CScript : public Component {
protected:
    GameEngine* m_game = nullptr;
    Entity*     m_entity;
    
    GameEngine* game() const { return m_game; }

public:
    explicit CScript(GameEngine* g, Entity* e) : m_game(g), m_entity(e) {}

    virtual ~CScript() = default;

    virtual void update(float dt) = 0;

    template<typename T>
    T& getComponent();

    Entity* parent();

    Entity* children(const std::string name);

    void setVisible(bool visible);
    
    virtual void onCollide(Entity* entity) {};    
};

class CAnimation : public Component {
public:
    Animation animation;

    CAnimation() : animation(Animation(sf::Texture())) {};
    CAnimation(Animation& a) : animation(a) {};
};
