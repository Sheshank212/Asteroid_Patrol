#include "missile.h"
#include "asteroid.h"
#define GLM_FORCE_RADIANS
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/vector_angle.hpp>

// CHANGE START - Initialize guidance system
Missile::Missile() : SceneNode("Missile") {
    speed = 30.0f;
    lifetime = 0.0f;
    max_lifetime = 5.0f;
    active = false;
    scale = glm::vec3(0.3f, 0.3f, 1.0f);

    // Guidance system initialization
    target_asteroid = nullptr;
    guidance_strength = 2.5f;        // 2.5 rad/s² turn rate
    min_speed = 15.0f;               // Maintains momentum
    max_range = 75.0f;               // Maximum acquisition range
    target_update_timer = 0.0f;
    target_update_interval = 0.1f;   // Reacquire every 0.1 seconds
    asteroid_list = nullptr;
}
// CHANGE END

// CHANGE START - Fire with target acquisition
void Missile::Fire(glm::vec3 start_pos, glm::quat start_orientation, std::vector<Asteroid*>* asteroids) {
    position = start_pos;
    orientation = start_orientation;
    active = true;
    lifetime = 0.0f;
    visible = true;
    asteroid_list = asteroids;
    target_update_timer = 0.0f;

    // Find initial target on launch
    FindTarget();
}
// CHANGE END

// CHANGE START - Update with heat-seeking guidance (FIXED)
void Missile::Update(float delta_time) {
    if (!active) return;

    lifetime += delta_time;
    if (lifetime >= max_lifetime) {
        active = false;
        visible = false;
        return;
    }

    // Target reacquisition timer
    target_update_timer += delta_time;
    if (target_update_timer >= target_update_interval) {
        target_update_timer = 0.0f;
        // Check if current target is still valid, if not find a new one
        if (!IsTargetValid()) {
            FindTarget();
        }
    }

    // Apply guidance if we have a target
    if (target_asteroid != nullptr && IsTargetValid()) {
        SteerTowardTarget(delta_time);
    }

    // FIX: Calculate forward direction BEFORE applying visual rotation
    glm::mat4 orientation_mat = glm::mat4_cast(orientation);
    glm::vec3 forward = glm::vec3(orientation_mat * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f));

    // Move forward (missile maintains speed)
    position += forward * speed * delta_time;

    // FIX: Visual rotation should only spin around forward axis, not change direction
    // Only apply visual rotation if NOT steering (to see guidance clearly)
    // Reduced rotation speed to avoid interference
    glm::quat visual_spin = glm::angleAxis(delta_time * 2.0f, forward);
    orientation = visual_spin * orientation;

    SceneNode::Update(delta_time);
}
// CHANGE END
glm::vec3 Missile::GetRayStart() {
    return position;
}

glm::vec3 Missile::GetRayDirection() {
    glm::mat4 orientation_mat = glm::mat4_cast(orientation);
    return glm::normalize(glm::vec3(orientation_mat * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f)));
}

// CHANGE START - Heat-seeking guidance system implementation

// Find nearest asteroid within 60° cone
void Missile::FindTarget() {
    if (!asteroid_list) {
        target_asteroid = nullptr;
        return;
    }

    Asteroid* nearest = nullptr;
    float nearest_distance = max_range;
    glm::vec3 forward = GetRayDirection();

    for (auto asteroid : *asteroid_list) {
        if (!asteroid->visible || asteroid->hit) continue;

        glm::vec3 to_asteroid = glm::normalize(asteroid->position - position);
        float distance = glm::length(asteroid->position - position);

        // Check if within range
        if (distance > max_range) continue;

        // Check if within 60° cone (cos(60°) = 0.5)
        float dot_product = glm::dot(forward, to_asteroid);
        if (dot_product < 0.5f) continue;  // Outside 60° cone

        // Found a closer target
        if (distance < nearest_distance) {
            nearest = asteroid;
            nearest_distance = distance;
        }
    }

    target_asteroid = nearest;
}

// FIX: Apply steering toward target with improved logic
void Missile::SteerTowardTarget(float delta_time) {
    if (!target_asteroid) return;

    // Calculate desired direction to target
    glm::vec3 to_target = target_asteroid->position - position;
    float distance_to_target = glm::length(to_target);
    if (distance_to_target < 0.1f) return; // Too close to steer

    to_target = glm::normalize(to_target);
    glm::vec3 current_forward = GetRayDirection();

    // Calculate rotation axis (cross product)
    glm::vec3 rotation_axis = glm::cross(current_forward, to_target);
    float cross_length = glm::length(rotation_axis);

    // If vectors are parallel or anti-parallel, no steering needed
    if (cross_length < 0.001f) return;

    rotation_axis = glm::normalize(rotation_axis);

    // Calculate angle between current direction and desired direction
    float dot_product = glm::dot(current_forward, to_target);
    dot_product = glm::clamp(dot_product, -1.0f, 1.0f); // Prevent NaN from acos
    float angle = acos(dot_product);

    // Limit turn rate based on guidance_strength (rad/s)
    float max_turn = guidance_strength * delta_time;
    angle = glm::min(angle, max_turn);

    // Apply rotation to orientation
    glm::quat turn = glm::angleAxis(angle, rotation_axis);
    orientation = turn * orientation;
    orientation = glm::normalize(orientation);
}

// Check if current target is still valid
bool Missile::IsTargetValid() {
    if (!target_asteroid) return false;
    if (!target_asteroid->visible || target_asteroid->hit) return false;

    // Check if target is still in range
    float distance = glm::length(target_asteroid->position - position);
    if (distance > max_range * 1.5f) return false;  // Allow some extra range

    return true;
}
// CHANGE END
