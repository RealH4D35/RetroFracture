#include "hallwaylevel.h"
#include <iostream>
#include <sstream>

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
    left_boundary_offset(0),  // Offset from left edge of image to playable area
    floor_offset(0),          // Offset from bottom of image to floor
    ceiling_level(0),         // Will be set after scaling
    right_boundary(0),        // 0 = infinite (no right boundary)
    nearby_interactable(nullptr),
    show_boundaries(true)     // Enable debug by default
{
    // Initialization complete - resources loaded in load() method
}

/**
 * Load hallway level resources
 * Loads background image and sets up level geometry
 */
void HallwayLevel::load() 
{
    // Load hallway background image (UPDATED: Using Apartment Hallway.png)
    background = load_bitmap("hallway_bg", "assets/envs/Apartment Hallway.png");
    
    if (!background) 
    {
        write_line("ERROR: Could not load hallway background!");
        return;
    }
    
    // Calculate scaling and positioning
    original_width = bitmap_width(background);
    original_height = bitmap_height(background);
    
    write_line("Loaded Apartment Hallway.png - Dimensions: " + 
               std::to_string(original_width) + "x" + std::to_string(original_height));
    
    // IMPORTANT: Adjust these values based on your image!
    // ====================================================
    // left_boundary_offset: How many pixels from the LEFT edge of the image 
    //                       is the actual playable hallway area?
    // Example: If there's 100px of empty wall/space on the left, set to 100
    left_boundary_offset = -100.0f;  // ADJUST THIS!
    
    // floor_offset: How many pixels from the BOTTOM of the image 
    //               is the actual floor level?
    // Example: If the floor visually appears 50px from bottom, set to 50
    floor_offset = 150.0f;  // ADJUST THIS!
    // ====================================================
    
    // Scale to fit screen height
    const float TARGET_HEIGHT = 450.0f;
    scale_factor = TARGET_HEIGHT / original_height;
    scaled_height = original_height * scale_factor;
    scaled_width = original_width * scale_factor;
    
    // Also scale the offsets
    left_boundary_offset *= scale_factor;
    floor_offset *= scale_factor;
    
    write_line("Scaled dimensions: " + 
               std::to_string(scaled_width) + "x" + std::to_string(scaled_height) +
               " (Scale factor: " + std::to_string(scale_factor) + ")");
    write_line("Adjusted left boundary offset: " + std::to_string(left_boundary_offset));
    write_line("Adjusted floor offset: " + std::to_string(floor_offset));
    
    // Center vertically
    y_offset = (600.0f - scaled_height) / 2.0f;
    
    // Calculate ground level: bottom of image minus floor offset
    ground_level = scaled_height - floor_offset;
    
    // Set ceiling level (top of playable area, e.g., ground level - 400)
    ceiling_level = ground_level - 400.0f;  // Adjust as needed
    
    // Right boundary: set to scaled_width (or 0 for infinite)
    // For a finite hallway, set to scaled_width (the image width in world coords)
    right_boundary = scaled_width;  // Playable area ends at image edge
    
    write_line("Ground level set to: " + std::to_string(ground_level) + 
               " (Y offset: " + std::to_string(y_offset) + ")");
    write_line("Boundaries: left=" + std::to_string(left_boundary_offset) +
               ", right=" + std::to_string(right_boundary) +
               ", ground=" + std::to_string(ground_level) +
               ", ceiling=" + std::to_string(ceiling_level));
    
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
    // Apply left_boundary_offset to shift the image so the playable area aligns with screen
    float draw_x = -camera_pos.x - left_boundary_offset;
    float draw_y = y_offset - camera_pos.y;
    
    // Draw scaled background
    drawing_options opts = option_scale_bmp(scale_factor, scale_factor);
    draw_bitmap(background, draw_x, draw_y, opts);
    
    // Draw all interactable objects
    for (const auto& interactable : interactables) 
    {
        interactable.draw(camera_pos, y_offset);
    }
    
    // Draw debug boundaries if enabled
    if (show_boundaries)
    {
        draw_boundaries(camera_pos);
    }
}

/**
 * Draw debug boundary lines and labels for hallway
 * @param camera_pos Camera position for world-to-screen conversion
 */
void HallwayLevel::draw_boundaries(const point_2d& camera_pos) const
{
    // Helper lambdas for coordinate conversion
    auto world_to_screen_x = [&](float world_x) -> float {
        return world_x - camera_pos.x;
    };
    
    auto world_to_screen_y = [&](float world_y) -> float {
        return world_y - camera_pos.y + y_offset;
    };
    
    color floor_ceiling_color = COLOR_RED;
    color wall_color = COLOR_GREEN;
    
    // --- Floor (red) ---
    float screen_floor = world_to_screen_y(ground_level);
    draw_line(floor_ceiling_color, 0, screen_floor, 800, screen_floor);
    draw_text("FLOOR", floor_ceiling_color, 10, screen_floor - 20);
    
    // --- Ceiling (red) ---
    float screen_ceiling = world_to_screen_y(ceiling_level);
    draw_line(floor_ceiling_color, 0, screen_ceiling, 800, screen_ceiling);
    draw_text("CEILING", floor_ceiling_color, 10, screen_ceiling + 5);
    
    // --- Left wall (green) ---
    float screen_left = world_to_screen_x(left_boundary_offset);
    if (screen_left >= -50 && screen_left <= 850)
    {
        draw_line(wall_color, screen_left, 0, screen_left, 600);
        draw_text("LEFT WALL", wall_color, screen_left + 5, 100);
    }
    
    // --- Right wall (green) - only if finite ---
    if (right_boundary > 0.0f)
    {
        float screen_right = world_to_screen_x(right_boundary);
        if (screen_right >= -50 && screen_right <= 850)
        {
            draw_line(wall_color, screen_right, 0, screen_right, 600);
            draw_text("RIGHT WALL", wall_color, screen_right - 80, 100);
        }
        else
        {
            draw_text("RIGHT WALL: " + std::to_string((int)right_boundary), wall_color, 600, 100);
        }
    }
    else
    {
        draw_text("RIGHT: INFINITE", wall_color, 650, 100);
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
    
    // Left boundary: left_boundary_offset is where the actual playable area starts
    const float LEFT_BOUNDARY = left_boundary_offset + SPRITE_HALF_WIDTH;
    if (pos.x < LEFT_BOUNDARY) 
    {
        pos.x = LEFT_BOUNDARY;
    }
    
    // Right boundary (if set)
    if (right_boundary > 0.0f)
    {
        const float RIGHT_BOUNDARY = right_boundary - SPRITE_HALF_WIDTH;
        if (pos.x > RIGHT_BOUNDARY)
        {
            pos.x = RIGHT_BOUNDARY;
        }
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
    
    // Ceiling collision (if defined)
    if (ceiling_level > 0.0f && pos.y < ceiling_level)
    {
        pos.y = ceiling_level;
        player.stop_vertical_movement();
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
    
    interactables.push_back(Interactable("door1", 80.0f, ground_level - 85.0f, 40.0f, 60.0f, "Apartment 101"));
    interactables.push_back(Interactable("door2", 240.0f, ground_level - 85.0f, 40.0f, 60.0f, "Apartment 102"));
    interactables.push_back(Interactable("door3", 390.0f, ground_level - 85.0f, 40.0f, 60.0f, "Apartment 103"));
    interactables.push_back(Interactable("door5", 880.0f, ground_level - 85.0f, 40.0f, 60.0f, "Apartment 105"));
    interactables.push_back(Interactable("door6", 1050.0f, ground_level - 85.0f, 40.0f, 60.0f, "Apartment 106"));
    interactables.push_back(Interactable("door7", 1210.0f, ground_level - 85.0f, 40.0f, 60.0f, "Apartment 107"));
    interactables.push_back(Interactable("hexit", 1435.0f, ground_level - 25.0f, 40.0f, 60.0f, "Exit To Lobby"));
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