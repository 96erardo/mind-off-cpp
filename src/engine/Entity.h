#pragma once
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <typeinfo>
#include <type_traits>
#include <utility>
#include "components/Components.h"

typedef std::vector<std::unique_ptr<Component>> Components;

class Entity {
    size_t               m_id = 0;
    std::string          m_tag = "default";
    std::string          m_name = "";
    Components           m_components;
    Entity*              m_parent;
    std::vector<Entity*> m_children;
    bool                 m_visible = true;
    bool                 m_active = true;

public:
    Entity(size_t id, const std::string& tag, const std::string& name);
    Entity(size_t id, const std::string& tag);
    ~Entity();

    size_t id() const;
    const std::string& name() const;
    const std::string& tag() const;
    bool isActive() const;
    void destroy();
    bool isVisible() const;
    void setVisible(bool visible);

    Entity* parent();
    Entity* children(const std::string& name);

    void setParent(Entity* e);
    void addChildren(Entity*);

    template <typename T, typename... TArgs>
    T& addComponent(TArgs&&... mArgs) {
        T* component = new T(std::forward<TArgs>(mArgs)...);
        std::unique_ptr<T> p{ component };

        m_components.push_back(std::move(p));

        return *component;
    }

    template <typename T>
    T& getComponent() {
        static_assert(std::is_base_of_v<Component, T>);

        for (const auto& component : m_components) {
            if (auto* match = dynamic_cast<T*>(component.get())) {
                return *match;
            }
        }

        throw std::runtime_error(
            std::string("Could not find Component: ") + typeid(T).name()
        );
    }

    template <typename T>
    void removeComponent() {
        static_assert(std::is_base_of_v<Component, T>);

        auto it = std::find_if(
            m_components.begin(),
            m_components.end(),
            [](const std::unique_ptr<Component>& component) {
                return dynamic_cast<T*>(component.get()) != nullptr;
            }
        );

        if (it != m_components.end()) {
            m_components.erase(it);
        }
    }

    template <typename T>
    bool hasComponent() const {
        static_assert(std::is_base_of_v<Component, T>);

        for (const auto& component : m_components) {
            if (auto* match = dynamic_cast<T*>(component.get())) {
                return true;
            }
        }

        return false;
    }
};

template<typename T>
T& CScript::getComponent() {
    return m_entity->getComponent<T>();
}
