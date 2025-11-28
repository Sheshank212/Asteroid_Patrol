#include "laser.h"
#include <glm/gtc/matrix_transform.hpp>

// CHANGE START - Initialize cooldown system
Laser::Laser() : SceneNode("Laser") {
    speed = 50.0f;  // Deprecated but kept for compatibility
    lifetime = 0.0f;
    max_lifetime = 3.0f;
    active = false;
    scale = glm::vec3(0.2f, 0.2f, 5.0f); // Long thin laser beam

    // Cooldown system initialization
    cooldown_timer = 0.0f;      // Ready to fire immediately
    max_cooldown = 0.8f;        // 0.8 seconds between shots
    recharge_rate = 1.25f;      // Recharges 1.25 units/second
    max_range = 50.0f;          // 50 unit maximum range
    beam_duration = 0.1f;       // Beam visible for 0.1 seconds
    beam_timer = 0.0f;
    is_firing = false;
    beam_start = glm::vec3(0.0f);
    beam_end = glm::vec3(0.0f);
}
// CHANGE END

// CHANGE START - Instant raycast beam (no travel time)
void Laser::Fire(glm::vec3 start_pos, glm::quat start_orientation) {
    if (!CanFire()) return;  // Check cooldown before firing

    position = start_pos;
    orientation = start_orientation;
    active = true;
    lifetime = 0.0f;
    visible = false;  // Beam is not a rendered object anymore

    // Start cooldown timer
    cooldown_timer = max_cooldown;

    // Set beam visualization
    is_firing = true;
    beam_timer = beam_duration;
    beam_start = start_pos;

    // Calculate beam end point (either max range or impact point)
    glm::vec3 direction = GetRayDirection();
    beam_end = beam_start + direction * max_range;
}
// CHANGE END

// CHANGE START - Update now handles cooldown recharge, not movement
void Laser::Update(float delta_time) {
    // Recharge cooldown timer
    if (cooldown_timer > 0.0f) {
        cooldown_timer -= recharge_rate * delta_time;
        if (cooldown_timer < 0.0f) {
            cooldown_timer = 0.0f;  // Clamp to 0
        }
    }

    // Update beam visualization timer
    if (is_firing) {
        beam_timer -= delta_time;
        if (beam_timer <= 0.0f) {
            is_firing = false;
            active = false;
        }
    }

    SceneNode::Update(delta_time);
}
// CHANGE END

// Legacy method for compatibility
glm::vec3 Laser::GetRayStart() {
    return position;
}

// CHANGE START - New methods for instant raycast beam system
bool Laser::CanFire() {
    return cooldown_timer <= 0.0f;
}

glm::vec3 Laser::GetRayOrigin() {
    return position;  // Beam origin is ship position
}

glm::vec3 Laser::GetRayDirection() {
    glm::mat4 orientation_mat = glm::mat4_cast(orientation);
    return glm::normalize(glm::vec3(orientation_mat * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f)));
}

void Laser::RenderBeam() {
    // This method is called from main.cpp to render the beam line
    // The actual OpenGL rendering will be done in main.cpp
    // This is just a placeholder for future expansion
}
// CHANGE END
