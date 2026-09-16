#pragma once
#include <SFML/Graphics.hpp>
#include<variant>
#include "graphics/Animation.h"

class Component {
public:
    bool has = false;
};

class CTransform : public Component {
public:
    sf::Vector2i  pos = { 0,0 };
    sf::Vector2i  prevPos = { 0,0 };
    sf::Vector2i  vel = { 0,0 };
    sf::Vector2i  scale = { 1,1 };
    int   angle = 0;

    CTransform() {};
    CTransform(const sf::Vector2i& p, const sf::Vector2i& v, int a) :
        pos(p),
        prevPos(p.x, p.y),
        vel(v),
        angle(a)
    {
    }
};


using Drawable = std::variant<std::monostate, sf::Sprite, sf::Text>;

class CDrawable : public Component {
public:
    Drawable obj;

    CDrawable() = default;

    CDrawable(const sf::Font& f) : obj(sf::Text(f)) {};

    CDrawable(const sf::Texture& t) : obj(sf::Sprite(t)) {};

    template<typename T>
    T& object() { return std::get<T>(obj); }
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
    Vec2                size = { 0,0 };
    Vec2                halfSize = { 0,0 };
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
