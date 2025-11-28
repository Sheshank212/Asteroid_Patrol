#ifndef LASER_H
#define LASER_H

#include "scene_node.h"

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

#endif // LASER_H
