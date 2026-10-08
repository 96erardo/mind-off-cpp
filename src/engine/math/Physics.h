#pragma once
#include <map>
#include "Vec2.h"
#include "engine/Entity.h"

class Physics {
private:
    float GetSnappedAngle(Entity* player);

public:
    Vec2 GetOverlap(Entity* a, Entity* b) const;
    Vec2 GetPreviousOverlap(Entity* a, Entity* b) const;

    bool areColliding(Entity* a, Entity* b) const;
};