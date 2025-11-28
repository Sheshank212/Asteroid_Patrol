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
