#include "Physics2D.hpp"
#include <algorithm>

namespace shakedrop {
void Physics2D::step(Body& b, float dt, float floorY, float leftX, float rightX) {
    if (!b.active || dt <= 0.f) return;
    dt = std::min(dt, 1.f / 30.f);

    b.velocity.y -= m_gravity * dt;
    b.position.x += b.velocity.x * dt;
    b.position.y += b.velocity.y * dt;
    b.rotation += b.angularVelocity * dt;

    if (b.position.y - b.radius < floorY) {
        b.position.y = floorY + b.radius;
        b.velocity.y = std::abs(b.velocity.y) * m_bounce;
        b.velocity.x *= 0.92f;
        b.angularVelocity *= 0.88f;
        if (std::abs(b.velocity.y) < 24.f) b.velocity.y = 0.f;
    }
    if (b.position.x - b.radius < leftX) {
        b.position.x = leftX + b.radius;
        b.velocity.x = std::abs(b.velocity.x) * m_bounce;
    } else if (b.position.x + b.radius > rightX) {
        b.position.x = rightX - b.radius;
        b.velocity.x = -std::abs(b.velocity.x) * m_bounce;
    }
}
}
