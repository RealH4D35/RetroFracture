#include "lvl1.h"
#include <iostream>
#include <sstream>

/**
 * Level1 constructor
 * Initializes apartment with default properties
 */
Level1::Level1() : 
    exit_door("exit_door", 100.0f, 610.0f, 40.0f, 60.0f, "EXIT TO HALLWAY"),
    door_triggered(false),
    show_boundaries(true)   // Enable boundary debug by default
{
    // Set apartment geometry and colors
    ground_level = 700.0f;                              // Grey floor starts at y=700
    ceiling_level = 50.0f;                              // Ceiling height
    left_boundary = 0.0f;                               // Left wall at x=0
    right_boundary = 550.0f;                           // Right wall at x=1200 (finite room width)
    
    background_color = COLOR_BLACK;                     // Black background
    
    write_line("Level 1 (Apartment 101) initialized");
    write_line("Boundaries: left=" + std::to_string(left_boundary) + 
               ", right=" + std::to_string(right_boundary) +
               ", ground=" + std::to_string(ground_level) + 
               ", ceiling=" + std::to_string(ceiling_level));
}

/**
 * Update apartment level
 * @param player Player reference for potential updates
 */
void Level1::update(Player& player) 
{
    // Simple apartment - minimal updates needed
}

/**
 * Draw entire apartment level
 * @param player Player reference (for potential relative drawing)
 * @param camera_pos Camera position for scrolling
 */
void Level1::draw(const Player& player, const point_2d& camera_pos) const 
{
    // Draw apartment elements in order (back to front)
    draw_background(camera_pos);
    
    // Draw exit door
    exit_door.draw(camera_pos, 0);
    
    // Draw debug boundaries if enabled
    if (show_boundaries)
    {
        draw_boundaries(camera_pos);
    }
}

/**
 * Draw apartment background
 * @param camera_pos Camera position (not used for solid color)
 */
void Level1::draw_background(const point_2d& camera_pos) const 
{
    clear_screen(background_color);  // Simple solid color background
}

/**
 * Draw debug boundary lines and labels
 * @param camera_pos Camera position for world-to-screen conversion
 */
void Level1::draw_boundaries(const point_2d& camera_pos) const 
{
    // Helper lambda to convert world Y to screen Y
    auto world_to_screen_y = [&](float world_y) -> float {
        return world_y - camera_pos.y;
    };
    
    // Helper lambda to convert world X to screen X
    auto world_to_screen_x = [&](float world_x) -> float {
        return world_x - camera_pos.x;
    };
    
    // Colors: Red for floor/ceiling, Green for walls
    color floor_ceiling_color = COLOR_RED;
    color wall_color = COLOR_GREEN;
    
    // --- Floor (red) ---
    float screen_floor = world_to_screen_y(ground_level - 30);
    draw_line(floor_ceiling_color, 0, screen_floor, 800, screen_floor);
    draw_text("FLOOR", floor_ceiling_color, 10, screen_floor - 20);
    
    // --- Ceiling (red) ---
    float screen_ceiling = world_to_screen_y(ceiling_level);
    draw_line(floor_ceiling_color, 0, screen_ceiling, 800, screen_ceiling);
    draw_text("CEILING", floor_ceiling_color, 10, screen_ceiling + 5);
    
    // --- Left wall (green) ---
    float screen_left = world_to_screen_x(left_boundary);
    // Only draw if within screen bounds (optional, but helpful)
    if (screen_left >= -50 && screen_left <= 850)
    {
        draw_line(wall_color, screen_left, 0, screen_left, 600);
        draw_text("LEFT WALL", wall_color, screen_left + 5, 100);
    }
    
    // --- Right wall (green) - finite boundary ---
    float screen_right = world_to_screen_x(right_boundary);
    if (screen_right >= -50 && screen_right <= 850)
    {
        draw_line(wall_color, screen_right, 0, screen_right, 600);
        draw_text("RIGHT WALL", wall_color, screen_right - 80, 100);
    }
    else
    {
        // Show label even if off-screen for reference
        draw_text("RIGHT WALL: " + std::to_string((int)right_boundary), wall_color, 600, 100);
    }
}

/**
 * Check player boundaries in apartment
 * @param player Player to check boundaries for
 */
void Level1::check_boundaries(Player& player) 
{
    point_2d pos = player.get_position();
    
    // Left boundary
    if (pos.x < left_boundary) 
    {
        pos.x = left_boundary;
    }
    
    // Right boundary
    if (pos.x > right_boundary) 
    {
        pos.x = right_boundary;
    }
    
    // Ground collision
    if (pos.y > ground_level) 
    {
        pos.y = ground_level;
        if (!player.get_is_grounded() && player.get_state() == STATE_FALL) 
        {
            player.set_state(STATE_IDLE);
        }
        player.set_grounded(true);
    }
    
    // Ceiling collision
    if (pos.y < ceiling_level) 
    {
        pos.y = ceiling_level;
        player.stop_vertical_movement();
    }
    
    // Apply corrected position
    player.set_position(pos);
}

/**
 * Check for player interactions in apartment
 * Currently only checks exit door proximity
 * @param player Player to check interactions for
 */
void Level1::check_interactions(const Player& player) 
{
    door_triggered = exit_door.check_collision(player.get_position());
}