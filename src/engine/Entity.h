#pragma once
#include <memory>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include "components/Components.h"

typedef std::tuple<
    CTransform,
    CText,
    CAnimation,
    CBoundingBox
> ComponentTuple;

class Entity {
    size_t         m_id = 0;
    std::string    m_tag = "default";
    bool           m_active = true;
    ComponentTuple m_components;
    std::unique_ptr<CScript> m_script;

public:
    Entity(size_t id, const std::string& tag);
    ~Entity();

    size_t id() const;
    std::string tag() const;
    bool isActive() const;
    void destroy();

    template <typename T, typename... TArgs>
    T& addComponent(TArgs&&... mArgs) {
        auto& component = getComponent<T>();
        component = T(std::forward<TArgs>(mArgs)...);
        component.has = true;

        return component;
    }

    template <typename T, typename... TArgs>
    T& addScript(TArgs&&... args) {
        static_assert(std::is_base_of_v<CScript, T>,
            "T must derive from CScript");

        m_script = std::make_unique<T>(std::forward<TArgs>(args)...);
        m_script->has = true;

        return static_cast<T&>(*m_script);
    }

    bool hasScript() const {
        return m_script != nullptr;
    }

    CScript& script() {
        return *m_script;
    }

    template <typename T>
    T& getComponent() {
        return std::get<T>(m_components);
    }

    template <typename T>
    void removeComponent() {
        auto& component = getComponent<T>();
        component = T();
        component.has = false;
    }

    template <typename T>
    bool hasComponent() const {
        return std::get<T>(m_components).has;
    }
};
