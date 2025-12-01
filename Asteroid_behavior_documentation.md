# Asteroid Entity Documentation
**Date:** December 1, 2025

## Overview
Asteroids are the primary obstacles and targets in Asteroid Patrol. They serve multiple functions:
- Obstacles that damage the ship (20 HP per collision)
- Targets for destruction (10 required for victory)
- Scoring opportunities (200pts laser, 100pts missile)

## Asteroid Structure

### Class Definition (include/asteroid.h)
- Inherits from SceneNode
- Properties: radius (collision), hit (destroyed state)
- Methods: CheckRayIntersection(), CheckMissileIntersection()

### Creation and Distribution
- Total: 100 asteroids in 5 concentric rings
- Ring 1: 15 asteroids @ 18 units
- Ring 2: 20 asteroids @ 28 units
- Ring 3: 25 asteroids @ 38 units
- Ring 4: 25 asteroids @ 48 units
- Ring 5: 15 asteroids @ 60 units

## Behavior

### Rotation
- Continuous slow spin (0.5 rad/s around Y-axis)
- Frame-rate independent using delta_time

### Positioning
- Stationary (no linear movement)
- Procedural placement with randomization:
  * Distance: ±6 units from ring radius
  * Angle: ±0.4 radians
  * Height: -15 to +15 units
- Scale variation: 0.7x to 2.5x

## Collision Detection

### Ray-Sphere (Laser)
- Instant raycast collision test
- Finds closest asteroid in laser path
- Uses quadratic equation for intersection

### Sphere-Sphere (Missile & Ship)
- Distance-based collision test
- Missile radius: 0.5 units
- Ship radius: 1.5 units
- Combined radius collision check

## Interactions with Game Objects

### With Laser
1. Ray intersection test on SPACE key
2. Mark hit, hide asteroid
3. Award 200 points
4. Increment asteroids_destroyed
5. Spawn explosion particles

### With Missile
1. Heat-seeking tracking per frame
2. Sphere collision test
3. Mark hit, hide asteroid
4. Award 100 points
5. Increment asteroids_destroyed
6. Spawn explosion particles

### With Ship
1. Collision test each frame
2. Mark hit, hide asteroid
3. Deal 20 damage to ship
4. Spawn explosion particles
5. Trigger game over if health <= 0

### With Particle System
- 500 particles spawn on destruction
- Color varies by destruction source:
  * Laser: Orange
  * Missile: Yellow-orange
  * Ship: Red-orange

## Visual Representation

### Mesh
- Procedural UV sphere
- LOD system: 10 subdivisions (small), 12 (large)
- No textures - procedural vertex colors
- Base color: Dark gray-brown (0.4, 0.35, 0.3)

### Lighting
- Phong shading
- Directional light
- Ambient + diffuse components
- No specular (rocky surface)

## Performance

### Optimizations
- LOD reduces polygons for small asteroids
- Visibility culling (only render visible asteroids)
- Static positions (no physics simulation)
- Collision only on visible, non-hit asteroids

### Metrics
- 100 asteroids = ~150,000 triangles total
- 60+ FPS on mid-range GPU
- <100 collision tests per frame

## Integration

### Scene Graph
- All asteroids children of scene root
- Stored in global vector: g_asteroids
- Independent transforms (no hierarchies)

### Global Access
- Missile targeting: Pass &g_asteroids
- Laser/Ship: Iterate through vector
- Win condition: Count asteroids_destroyed

## Summary
Asteroids serve as multi-purpose elements combining obstacles, targets, and scoring. The design balances challenge, performance, and visual appeal through procedural generation, efficient collision detection, and optimized rendering.

---
**END OF DOCUMENTATION**
