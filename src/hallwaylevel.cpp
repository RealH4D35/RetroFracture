#include "hallwaylevel.h"
#include <iostream>

/**
 * HallwayLevel constructor
 * Initializes with default values in declaration order
 */
HallwayLevel::HallwayLevel() : 
    original_width(0), 
    original_height(0),
    scaled_width(0), 
    scaled_height(0),
    scale_factor(0), 
    y_offset(0), 
    ground_level(0),
    nearby_interactable(nullptr)
{
    // Initialization complete - resources loaded in load() method
}

/**
 * Load hallway level resources
 * Loads background image and sets up level geometry
 */
void HallwayLevel::load() 
{
    // Load hallway background image
    background = load_bitmap("hallway_bg", "assets/envs/Apartment Hallway.png");
    
    if (!background) 
    {
        write_line("ERROR: Could not load hallway background!");
        return;
    }
    
    // Calculate scaling and positioning
    original_width = bitmap_width(background);
    original_height = bitmap_height(background);
    
    // Scale to fit screen width (800px)
    scale_factor = 800.0f / original_width;
    scaled_width = original_width * scale_factor;
    scaled_height = original_height * scale_factor;
    
    // Center vertically and calculate ground level
    y_offset = (600.0f - scaled_height) / 2.0f;
    ground_level = scaled_height - 189.0f;  // Ground offset from bottom
    
    // Setup interactable objects
    setup_interactables();
    
    write_line("Hallway level loaded successfully");
}

/**
 * Unload hallway level resources
 * Cleans up level data
 */
void HallwayLevel::unload() 
{
    nearby_interactable = nullptr;
    interactables.clear();
}

/**
 * Update hallway level state
 * @param player Reference to player for potential updates
 */
void HallwayLevel::update(Player& player) 
{
    // Update all interactables (animations, timers, etc.)
    for (auto& interactable : interactables) 
    {
        interactable.update();
    }
}

/**
 * Draw hallway level
 * @param camera_pos Current camera position for parallax/scrolling
 */
void HallwayLevel::draw(const point_2d& camera_pos) const 
{
    // Clear the screen to black before drawing hallway
    clear_screen(COLOR_BLACK);
    
    // Calculate draw position based on camera
    float draw_x = -camera_pos.x;
    float draw_y = y_offset - camera_pos.y;
    
    // Draw scaled background
    drawing_options opts = option_scale_bmp(scale_factor, scale_factor);
    draw_bitmap(background, draw_x, draw_y, opts);
    
    // Draw all interactable objects
    for (const auto& interactable : interactables) 
    {
        interactable.draw(camera_pos, y_offset);
    }
}

/**
 * Check player boundaries in hallway
 * @param player Player to check boundaries for
 */
void HallwayLevel::check_boundaries(Player& player) 
{
    point_2d pos = player.get_position();
    const float SPRITE_HALF_WIDTH = 48.0f;
    
    // Left boundary (prevent going through left wall)
    if (pos.x < SPRITE_HALF_WIDTH) 
    {
        pos.x = SPRITE_HALF_WIDTH;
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
    
    // Apply corrected position
    player.set_position(pos);
}

/**
 * Check for player interactions with objects
 * @param player Player to check interactions for
 */
void HallwayLevel::check_interactions(const Player& player) 
{
    nearby_interactable = nullptr;
    
    // Check proximity to each interactable
    for (auto& interactable : interactables) 
    {
        if (interactable.check_collision(player.get_position())) 
        {
            nearby_interactable = &interactable;
            break;  // Only one nearby interactable at a time
        }
    }
}

/**
 * Setup hallway interactable objects
 * Creates doors and other interactive elements
 */
void HallwayLevel::setup_interactables() 
{
    interactables.clear();
    nearby_interactable = nullptr;
    
    // Add apartment doors along hallway
    // Format: ID, X, Y, Width, Height, Label
    interactables.push_back(Interactable("door1", 195.0f, ground_level - 80.0f, 40.0f, 60.0f, "APARTMENT 101"));
    interactables.push_back(Interactable("door2", 355.0f, ground_level - 80.0f, 40.0f, 60.0f, "APARTMENT 102"));
    
    write_line("Hallway: Added " + std::to_string(interactables.size()) + " interactables");
}

/**
 * Trigger interaction with specific object
 * @param id ID of interactable to trigger
 */
void HallwayLevel::trigger_interaction(const std::string& id) 
{
    for (auto& interactable : interactables) 
    {
        if (interactable.get_id() == id && !interactable.get_is_triggered()) 
        {
            interactable.trigger();
            break;
        }
    }
}