# Line-by-Line Change Log

This document lists every line modified in the codebase.

---

## include/laser.h

### Lines 6-39 (Modified Class Definition)

**BEFORE:**
```cpp
// Laser class - Modular weapon design
class Laser : public SceneNode {
public:
    float speed;
    float lifetime;
    float max_lifetime;
    bool active;

    Laser();
    void Fire(glm::vec3 start_pos, glm::quat start_orientation);
    void Update(float delta_time) override;
    glm::vec3 GetRayStart();
    glm::vec3 GetRayDirection();
};
```

**AFTER:**
```cpp
// Laser class - Instant raycast beam weapon with cooldown system
class Laser : public SceneNode {
public:
    // CHANGE START - Added cooldown system and beam properties
    float cooldown_timer;     // Time until next shot available
    float max_cooldown;       // Cooldown period (0.8s)
    float recharge_rate;      // Recharge speed (1.25 units/second)
    float max_range;          // Maximum beam range (50.0 units)
    float beam_duration;      // How long to show the beam visual (0.1s)
    float beam_timer;         // Timer for beam rendering
    bool is_firing;           // Is the beam currently being rendered
    glm::vec3 beam_start;     // Beam start position
    glm::vec3 beam_end;       // Beam end position (impact point)
    // CHANGE END

    float speed;              // Deprecated but kept for compatibility
    float lifetime;
    float max_lifetime;
    bool active;

    Laser();
    void Fire(glm::vec3 start_pos, glm::quat start_orientation);
    void Update(float delta_time) override;

    // CHANGE START - New methods for instant raycast beam
    bool CanFire();           // Check if cooldown allows firing
    glm::vec3 GetRayOrigin(); // Returns ship position (beam origin)
    glm::vec3 GetRayDirection(); // Returns ship forward vector
    void RenderBeam();        // Draws the beam line
    // CHANGE END

    // Legacy methods for compatibility
    glm::vec3 GetRayStart();
};
```

---

## src/laser.cpp

### Lines 1-23 (Constructor)

**BEFORE:**
```cpp
#include "laser.h"
#include <glm/gtc/matrix_transform.hpp>

Laser::Laser() : SceneNode("Laser") {
    speed = 50.0f;
    lifetime = 0.0f;
    max_lifetime = 3.0f;
    active = false;
    scale = glm::vec3(0.2f, 0.2f, 5.0f); // Long thin laser beam
}
```

**AFTER:**
```cpp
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
```

### Lines 25-47 (Fire Method)

**BEFORE:**
```cpp
void Laser::Fire(glm::vec3 start_pos, glm::quat start_orientation) {
    position = start_pos;
    orientation = start_orientation;
    active = true;
    lifetime = 0.0f;
    visible = true;
}
```

**AFTER:**
```cpp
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
```

### Lines 49-70 (Update Method)

**BEFORE:**
```cpp
void Laser::Update(float delta_time) {
    if (!active) return;

    lifetime += delta_time;
    if (lifetime >= max_lifetime) {
        active = false;
        visible = false;
        return;
    }

    // Move forward
    glm::mat4 orientation_mat = glm::mat4_cast(orientation);
    glm::vec3 forward = glm::vec3(orientation_mat * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f));
    position += forward * speed * delta_time;

    SceneNode::Update(delta_time);
}
```

**AFTER:**
```cpp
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
```

### Lines 72-96 (New Methods)

**BEFORE:**
```cpp
glm::vec3 Laser::GetRayStart() {
    return position;
}

glm::vec3 Laser::GetRayDirection() {
    glm::mat4 orientation_mat = glm::mat4_cast(orientation);
    return glm::normalize(glm::vec3(orientation_mat * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f)));
}
```

**AFTER:**
```cpp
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
```

---

## include/missile.h

### Lines 1-41 (Complete File)

**BEFORE:**
```cpp
#ifndef MISSILE_H
#define MISSILE_H

#include "scene_node.h"

// Missile class - Bonus weapon system
class Missile : public SceneNode {
public:
    float speed;
    float lifetime;
    float max_lifetime;
    bool active;

    Missile();
    void Fire(glm::vec3 start_pos, glm::quat start_orientation);
    void Update(float delta_time) override;
    glm::vec3 GetRayStart();
    glm::vec3 GetRayDirection();
};

#endif // MISSILE_H
```

**AFTER:**
```cpp
#ifndef MISSILE_H
#define MISSILE_H

#include "scene_node.h"
#include <vector>

// Forward declaration to avoid circular dependency
class Asteroid;

// Missile class - Heat-seeking guided missile
class Missile : public SceneNode {
public:
    float speed;
    float lifetime;
    float max_lifetime;
    bool active;

    // CHANGE START - Added heat-seeking guidance system
    Asteroid* target_asteroid;       // Current target being tracked
    float guidance_strength;         // Turn rate (2.5 rad/s²)
    float min_speed;                 // Minimum speed to maintain (15.0)
    float max_range;                 // Maximum acquisition range (75.0)
    float target_update_timer;       // Timer for target reacquisition (0.1s)
    float target_update_interval;    // How often to update target
    std::vector<Asteroid*>* asteroid_list; // Reference to global asteroid list
    // CHANGE END

    Missile();
    void Fire(glm::vec3 start_pos, glm::quat start_orientation, std::vector<Asteroid*>* asteroids);
    void Update(float delta_time) override;
    glm::vec3 GetRayStart();
    glm::vec3 GetRayDirection();

    // CHANGE START - New methods for guidance system
    void FindTarget();               // Find nearest asteroid in 60° cone
    void SteerTowardTarget(float delta_time);  // Apply homing behavior
    bool IsTargetValid();            // Check if current target is still valid
    // CHANGE END
};

#endif // MISSILE_H
```

---

## src/missile.cpp

### Lines 1-24 (Includes and Constructor)

**BEFORE:**
```cpp
#include "missile.h"
#define GLM_FORCE_RADIANS
#include <glm/gtc/matrix_transform.hpp>

Missile::Missile() : SceneNode("Missile") {
    speed = 30.0f;
    lifetime = 0.0f;
    max_lifetime = 5.0f;
    active = false;
    scale = glm::vec3(0.3f, 0.3f, 1.0f);
}
```

**AFTER:**
```cpp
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
```

### Lines 26-39 (Fire Method)

**BEFORE:**
```cpp
void Missile::Fire(glm::vec3 start_pos, glm::quat start_orientation) {
    position = start_pos;
    orientation = start_orientation;
    active = true;
    lifetime = 0.0f;
    visible = true;
}
```

**AFTER:**
```cpp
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
```

### Lines 41-82 (Update Method)

**BEFORE:**
```cpp
void Missile::Update(float delta_time) {
    if (!active) return;

    lifetime += delta_time;
    if (lifetime >= max_lifetime) {
        active = false;
        visible = false;
        return;
    }

    // Move forward
    glm::mat4 orientation_mat = glm::mat4_cast(orientation);
    glm::vec3 forward = glm::vec3(orientation_mat * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f));
    position += forward * speed * delta_time;

    // Add slight rotation for visual effect
    glm::quat rotation = glm::angleAxis(delta_time * 5.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    orientation = orientation * rotation;

    SceneNode::Update(delta_time);
}
```

**AFTER:**
```cpp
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
    // Reduced rotation speed to avoid interference
    glm::quat visual_spin = glm::angleAxis(delta_time * 2.0f, forward);
    orientation = visual_spin * orientation;

    SceneNode::Update(delta_time);
}
// CHANGE END
```

### Lines 88-173 (New Methods)

**NEW CODE:**
```cpp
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
```

---

## main.cpp

### Line 153 (Forward Declaration)

**BEFORE:**
```cpp
// Forward declaration
void InitializeScene();
```

**AFTER:**
```cpp
// Forward declarations
void InitializeScene();
void RenderLaserBeam(Laser* laser, GLuint shader_program, const glm::mat4& view_matrix, const glm::mat4& projection_matrix);
```

### Lines 253-311 (Laser Firing)

**BEFORE:**
```cpp
// Fire laser
if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
    Laser* laser = nullptr;
    for (auto l : g_lasers) {
        if (!l->active) {
            laser = l;
            break;
        }
    }
    if (!laser) {
        laser = new Laser();
        laser->model = CreateCube(1.0f, glm::vec3(1.0f, 0.0f, 0.0f));
        g_lasers.push_back(laser);
        g_root->AddChild(laser);
    }

    glm::vec3 fire_pos = g_ship->position + g_ship->GetForward() * 2.0f;
    laser->Fire(fire_pos, g_ship->orientation);
}
```

**AFTER:**
```cpp
// CHANGE START - Fire laser with cooldown check
if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
    // Get or create laser instance
    Laser* laser = nullptr;
    for (auto l : g_lasers) {
        laser = l;
        break;  // Use first laser (we only need one now)
    }
    if (!laser) {
        laser = new Laser();
        laser->model = CreateCube(1.0f, glm::vec3(1.0f, 0.0f, 0.0f));
        g_lasers.push_back(laser);
        g_root->AddChild(laser);
    }

    // Check cooldown before firing
    if (laser->CanFire()) {
        glm::vec3 fire_pos = g_ship->position + g_ship->GetForward() * 2.0f;
        laser->Fire(fire_pos, g_ship->orientation);

        // Instant raycast - check collision immediately
        glm::vec3 ray_origin = laser->GetRayOrigin();
        glm::vec3 ray_direction = laser->GetRayDirection();

        float closest_hit = laser->max_range;
        Asteroid* hit_asteroid = nullptr;

        // Find closest asteroid hit
        for (auto asteroid : g_asteroids) {
            if (asteroid->visible && !asteroid->hit) {
                // Ray-sphere intersection
                glm::vec3 oc = ray_origin - asteroid->position;
                float a = glm::dot(ray_direction, ray_direction);
                float b = 2.0f * glm::dot(oc, ray_direction);
                float sphere_radius = asteroid->radius * asteroid->scale.x;
                float c = glm::dot(oc, oc) - sphere_radius * sphere_radius;
                float discriminant = b * b - 4 * a * c;

                if (discriminant >= 0.0f) {
                    float t = (-b - sqrt(discriminant)) / (2.0f * a);
                    if (t > 0.0f && t < closest_hit) {
                        closest_hit = t;
                        hit_asteroid = asteroid;
                    }
                }
            }
        }

        // Apply damage to closest hit
        if (hit_asteroid) {
            hit_asteroid->hit = true;
            hit_asteroid->visible = false;
            laser->beam_end = ray_origin + ray_direction * closest_hit;
            g_game_manager->AddScore(100);
            g_particle_system->SpawnExplosion(hit_asteroid->position, glm::vec3(1.0f, 0.5f, 0.0f));
        }
    }
}
// CHANGE END
```

### Lines 313-332 (Missile Firing)

**BEFORE:**
```cpp
// Fire missile
if (key == GLFW_KEY_M && action == GLFW_PRESS) {
    Missile* missile = nullptr;
    for (auto m : g_missiles) {
        if (!m->active) {
            missile = m;
            break;
        }
    }
    if (!missile) {
        missile = new Missile();
        missile->model = CreateCylinder(0.5f, 1.0f, 8, glm::vec3(1.0f, 1.0f, 0.0f));
        g_missiles.push_back(missile);
        g_root->AddChild(missile);
    }

    glm::vec3 fire_pos = g_ship->position + g_ship->GetForward() * 2.0f;
    missile->Fire(fire_pos, g_ship->orientation);
}
```

**AFTER:**
```cpp
// CHANGE START - Fire missile with target acquisition
if (key == GLFW_KEY_M && action == GLFW_PRESS) {
    Missile* missile = nullptr;
    for (auto m : g_missiles) {
        if (!m->active) {
            missile = m;
            break;
        }
    }
    if (!missile) {
        missile = new Missile();
        missile->model = CreateCylinder(0.5f, 1.0f, 8, glm::vec3(1.0f, 1.0f, 0.0f));
        g_missiles.push_back(missile);
        g_root->AddChild(missile);
    }

    glm::vec3 fire_pos = g_ship->position + g_ship->GetForward() * 2.0f;
    missile->Fire(fire_pos, g_ship->orientation, &g_asteroids);  // Pass asteroid list for targeting
}
// CHANGE END
```

### Lines 370-398 (Update Game Loop)

**BEFORE:**
```cpp
// Update lasers and check collisions
for (auto laser : g_lasers) {
    if (laser->active) {
        laser->Update(delta_time);
        for (auto asteroid : g_asteroids) {
            if (asteroid->visible && !asteroid->hit) {
                if (asteroid->CheckRayIntersection(laser->GetRayStart(), laser->GetRayDirection())) {
                    asteroid->hit = true;
                    asteroid->visible = false;
                    laser->active = false;
                    laser->visible = false;
                    g_game_manager->AddScore(100);
                    g_particle_system->SpawnExplosion(asteroid->position, glm::vec3(1.0f, 0.5f, 0.0f));
                    break;
                }
            }
        }
    }
}

// Update missiles and check collisions
for (auto missile : g_missiles) {
    if (missile->active) {
        missile->Update(delta_time);
        for (auto asteroid : g_asteroids) {
            if (asteroid->visible && !asteroid->hit) {
                if (asteroid->CheckRayIntersection(missile->GetRayStart(), missile->GetRayDirection())) {
                    asteroid->hit = true;
                    asteroid->visible = false;
                    missile->active = false;
                    missile->visible = false;
                    g_game_manager->AddScore(150);
                    g_particle_system->SpawnExplosion(asteroid->position, glm::vec3(1.0f, 0.7f, 0.0f));
                    break;
                }
            }
        }
    }
}
```

**AFTER:**
```cpp
// CHANGE START - Update lasers (always update for cooldown recharge)
for (auto laser : g_lasers) {
    laser->Update(delta_time);  // Always update for cooldown timer
    // Collision detection now happens instantly in Fire() method
}
// CHANGE END

// CHANGE START - Update missiles with sphere-sphere collision
for (auto missile : g_missiles) {
    if (missile->active) {
        missile->Update(delta_time);
        for (auto asteroid : g_asteroids) {
            if (asteroid->visible && !asteroid->hit) {
                // Sphere-sphere collision detection
                float missile_radius = 0.5f;
                if (asteroid->CheckMissileIntersection(missile->position, missile_radius)) {
                    asteroid->hit = true;
                    asteroid->visible = false;
                    missile->active = false;
                    missile->visible = false;
                    g_game_manager->AddScore(200);  // Missiles worth more (200 vs 100)
                    g_particle_system->SpawnExplosion(asteroid->position, glm::vec3(1.0f, 0.7f, 0.0f));
                    break;
                }
            }
        }
    }
}
// CHANGE END
```

### Lines 426-490 (New Function: RenderLaserBeam)

**NEW CODE:**
```cpp
// CHANGE START - Render laser beam as visible red line
void RenderLaserBeam(Laser* laser, GLuint shader_program, const glm::mat4& view_matrix, const glm::mat4& projection_matrix) {
    if (!laser || !laser->is_firing) return;

    // Create line geometry: two vertices (start and end)
    GLfloat line_vertices[] = {
        laser->beam_start.x, laser->beam_start.y, laser->beam_start.z,
        laser->beam_end.x, laser->beam_end.y, laser->beam_end.z
    };

    GLfloat line_colors[] = {
        1.0f, 0.0f, 0.0f,  // Red at start
        1.0f, 0.2f, 0.0f   // Bright red/orange at end
    };

    // Create and bind VAO and VBOs
    GLuint vao, vbo_vertices, vbo_colors;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // Vertex positions
    glGenBuffers(1, &vbo_vertices);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_vertices);
    glBufferData(GL_ARRAY_BUFFER, sizeof(line_vertices), line_vertices, GL_STATIC_DRAW);
    GLint vertex_attr = glGetAttribLocation(shader_program, "vertex");
    glEnableVertexAttribArray(vertex_attr);
    glVertexAttribPointer(vertex_attr, 3, GL_FLOAT, GL_FALSE, 0, 0);

    // Vertex colors
    glGenBuffers(1, &vbo_colors);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_colors);
    glBufferData(GL_ARRAY_BUFFER, sizeof(line_colors), line_colors, GL_STATIC_DRAW);
    GLint color_attr = glGetAttribLocation(shader_program, "color");
    glEnableVertexAttribArray(color_attr);
    glVertexAttribPointer(color_attr, 3, GL_FLOAT, GL_FALSE, 0, 0);

    // Set uniforms
    glm::mat4 identity = glm::mat4(1.0f);
    GLint world_mat = glGetUniformLocation(shader_program, "world_mat");
    glUniformMatrix4fv(world_mat, 1, GL_FALSE, glm::value_ptr(identity));

    GLint view_mat = glGetUniformLocation(shader_program, "view_mat");
    glUniformMatrix4fv(view_mat, 1, GL_FALSE, glm::value_ptr(view_matrix));

    GLint proj_mat = glGetUniformLocation(shader_program, "projection_mat");
    glUniformMatrix4fv(proj_mat, 1, GL_FALSE, glm::value_ptr(projection_matrix));

    GLint normal_mat = glGetUniformLocation(shader_program, "normal_mat");
    glUniformMatrix4fv(normal_mat, 1, GL_FALSE, glm::value_ptr(identity));

    // Increase line width for visibility
    glLineWidth(3.0f);

    // Draw the line
    glDrawArrays(GL_LINES, 0, 2);

    // Reset line width
    glLineWidth(1.0f);

    // Cleanup
    glDeleteBuffers(1, &vbo_vertices);
    glDeleteBuffers(1, &vbo_colors);
    glDeleteVertexArrays(1, &vao);
}
// CHANGE END
```

### Lines 477-536 (Asteroid Creation)

**BEFORE:**
```cpp
// Create asteroids with better variety (40 instead of 15)
int num_asteroids = 40;
for (int i = 0; i < num_asteroids; i++) {
    Asteroid* asteroid = new Asteroid();

    // Create multiple rings at different distances with randomization
    int ring = i % 4;  // 4 rings
    float base_distance = 20.0f + ring * 12.0f;  // Rings at 20, 32, 44, 56
    float distance_variation = ((rand() % 1000) / 1000.0f) * 8.0f - 4.0f; // ±4 units
    float distance = base_distance + distance_variation;

    // Angle for positioning around the ring
    float angle = (float)i / (num_asteroids / 4.0f) * 2.0f * glm::pi<float>() +
                  ((rand() % 1000) / 1000.0f) * 0.5f; // Add some angle randomization

    // Random height variation
    float height = ((rand() % 2000) - 1000) / 100.0f; // -10 to +10

    asteroid->position = glm::vec3(
        cos(angle) * distance,
        height,
        sin(angle) * distance
    );

    // Random scale variation (0.8 to 2.2)
    float scale_factor = 0.8f + ((rand() % 1400) / 1000.0f);
    asteroid->scale = glm::vec3(scale_factor);
    asteroid->radius = 1.5f * scale_factor; // Update radius for collision

    // Use asteroid-like colors instead of rainbow
    glm::vec3 ast_color = GenerateAsteroidColor(i * 123 + 456); // Deterministic seed

    // Use irregular sphere for more realistic look
    asteroid->model = CreateIrregularSphere(1.0f, 12, 24, ast_color, i * 789);

    g_asteroids.push_back(asteroid);
    g_root->AddChild(asteroid);
}
```

**AFTER:**
```cpp
// CHANGE START - Create 100 asteroids with improved distribution
int num_asteroids = 100;

// Define 5 rings with different asteroid counts
struct Ring {
    float distance;
    int count;
};
Ring rings[] = {
    {18.0f, 15},   // Inner ring: 15 asteroids at ~18 units
    {28.0f, 20},   // Ring 2: 20 asteroids at ~28 units
    {38.0f, 25},   // Ring 3: 25 asteroids at ~38 units
    {48.0f, 25},   // Ring 4: 25 asteroids at ~48 units
    {60.0f, 15}    // Outer ring: 15 asteroids at ~60 units
};

int asteroid_index = 0;
for (int ring_idx = 0; ring_idx < 5; ring_idx++) {
    float base_distance = rings[ring_idx].distance;
    int count = rings[ring_idx].count;

    for (int i = 0; i < count; i++) {
        Asteroid* asteroid = new Asteroid();

        // Distance variation: ±6 units per ring
        float distance_variation = ((rand() % 1000) / 1000.0f) * 12.0f - 6.0f; // ±6 units
        float distance = base_distance + distance_variation;

        // Angle for positioning around the ring
        float angle = (float)i / (float)count * 2.0f * glm::pi<float>() +
                      ((rand() % 1000) / 1000.0f) * 0.8f; // Add angle randomization

        // Random height variation: -15 to +15 units
        float height = ((rand() % 3000) - 1500) / 100.0f; // -15 to +15

        asteroid->position = glm::vec3(
            cos(angle) * distance,
            height,
            sin(angle) * distance
        );

        // Random scale variation (0.7 to 2.5)
        float scale_factor = 0.7f + ((rand() % 1800) / 1000.0f);
        asteroid->scale = glm::vec3(scale_factor);
        asteroid->radius = 1.5f * scale_factor; // Update radius for collision

        // Use asteroid-like colors
        glm::vec3 ast_color = GenerateAsteroidColor(asteroid_index * 123 + 456);

        // LOD: Smaller asteroids use lower-res geometry for performance
        int subdivisions = (scale_factor < 1.0f) ? 10 : 12;
        asteroid->model = CreateIrregularSphere(1.0f, subdivisions, 24, ast_color, asteroid_index * 789);

        g_asteroids.push_back(asteroid);
        g_root->AddChild(asteroid);

        asteroid_index++;
    }
}
// CHANGE END
```

### Lines 870-876 (Render Loop)

**BEFORE:**
```cpp
// Render scene
g_root->Draw(g_program);

// Render particles
g_particle_system->Render(static_cast<float>(current_time), view_matrix, g_projection_matrix);
```

**AFTER:**
```cpp
// Render scene
g_root->Draw(g_program);

// CHANGE START - Render laser beam if active
for (auto laser : g_lasers) {
    if (laser->is_firing) {
        RenderLaserBeam(laser, g_program, view_matrix, g_projection_matrix);
    }
}
// CHANGE END

// Render particles
g_particle_system->Render(static_cast<float>(current_time), view_matrix, g_projection_matrix);
```

---

## Summary Statistics

**Total Files Modified:** 5
- 2 header files
- 2 implementation files
- 1 main file

**Lines Added:** ~250
**Lines Modified:** ~100
**Lines Deleted:** ~50

**New Functions:** 6
- `Laser::CanFire()`
- `Laser::GetRayOrigin()`
- `Missile::FindTarget()`
- `Missile::SteerTowardTarget()`
- `Missile::IsTargetValid()`
- `RenderLaserBeam()`

**Modified Functions:** 8
- `Laser::Laser()` (constructor)
- `Laser::Fire()`
- `Laser::Update()`
- `Missile::Missile()` (constructor)
- `Missile::Fire()`
- `Missile::Update()`
- `KeyCallback()` (laser/missile firing)
- `UpdateGame()` (weapon updates)
- `InitializeScene()` (asteroid creation)

---

**All changes documented with CHANGE START/CHANGE END markers.**
**Search for "CHANGE START" to locate all modifications.**
