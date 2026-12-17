#pragma once
#include <cmath>

namespace shakedrop {
struct Vec2 {
    float x = 0.f;
    float y = 0.f;
};

struct Body {
    Vec2 position;
    Vec2 velocity;
    float rotation = 0.f;
    float angularVelocity = 0.f;
    float radius = 16.f;
    bool active = false;
};

class Physics2D {
public:
    void setGravity(float value) { m_gravity = value; }
    void setBounce(float value) { m_bounce = value; }
    void step(Body& body, float dt, float floorY, float leftX, float rightX);

private:
    float m_gravity = 980.f;
    float m_bounce = 0.65f;
};
}
