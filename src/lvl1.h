#ifndef LVL1_H
#define LVL1_H

#include "splashkit.h"
#include "player.h"
#include "interactable.h"

/**
 * Level 1 - Apartment 101 class
 * Simple apartment level with configurable boundaries
 */
class Level1 
{
private:
    float ground_level;        // Walkable ground level (floor Y)
    float ceiling_level;       // Ceiling Y (top boundary)
    float left_boundary;       // Left wall X
    float right_boundary;      // Right wall X (set >0 for finite boundary)
    
    color background_color;    // Background color
    color floor_color;         // Floor color
    
    Interactable exit_door;    // Exit door back to hallway
    bool door_triggered;       // Door interaction state
    
    bool show_boundaries;      // Debug flag for drawing boundaries

public:
    Level1();                  // Constructor
    
    // Level methods
    void update(Player& player);                          // Update level state
    void draw(const Player& player, const point_2d& camera_pos) const; // Draw level
    void check_boundaries(Player& player);                // Check player boundaries
    void check_interactions(const Player& player);        // Check for interactions
    
    // Getters
    float get_ground_level() const { return ground_level; }
    bool is_door_triggered() const { return door_triggered; }
    void reset_door() { door_triggered = false; }
    
    // Boundary setters (for tuning)
    void set_ground_level(float y) { ground_level = y; }
    void set_ceiling_level(float y) { ceiling_level = y; }
    void set_left_boundary(float x) { left_boundary = x; }
    void set_right_boundary(float x) { right_boundary = x; }
    
    // Color setters
    void set_background_color(color bg) { background_color = bg; }
    void set_floor_color(color floor) { floor_color = floor; }
    
    // Debug control
    void set_show_boundaries(bool show) { show_boundaries = show; }
    bool get_show_boundaries() const { return show_boundaries; }
    
    // Drawing helper methods
    void draw_background(const point_2d& camera_pos) const;  // Draw background
    void draw_floor(const point_2d& camera_pos) const;       // Draw floor
    void draw_grid() const;                                  // Draw reference grid
    void draw_boundaries(const point_2d& camera_pos) const;  // Draw boundary lines & labels
};

#endif