#include "lvl1.h"
#include <iostream>
#include <sstream>

Level1::Level1()
    : original_width(0), original_height(0),
      scaled_width(0), scaled_height(0),
      scale_factor(0), y_offset(0),
      world_left_boundary(0), world_right_boundary(0),
      ground_level(0), ceiling_level(0),
      image_offset_x(0),
      exit_door("exit_door", 100.0f, 610.0f, 40.0f, 60.0f, "EXIT TO HALLWAY"),
      door_triggered(false),
      show_boundaries(true)
{
    // Boundaries and image will be set in load()
}

void Level1::load()
{
    background = load_bitmap("lvl1_bg", "assets/envs/lvl1_platform.png");
    if (!background) {
        write_line("ERROR: Could not load apartment background!");
        return;
    }

    original_width  = bitmap_width(background);
    original_height = bitmap_height(background);
    write_line("Loaded lvl1_platform.png - Dimensions: " +
               std::to_string(original_width) + "x" + std::to_string(original_height));

    // Scale image to fit screen height (similar to hallway)
    const float TARGET_HEIGHT = 600.0f;   // full screen height for the apartment
    scale_factor = TARGET_HEIGHT / original_height;
    scaled_height = original_height * scale_factor;
    scaled_width  = original_width  * scale_factor;

    // --- Explicit world boundaries (independent of image) ---
    world_left_boundary  = 0.0f;
    world_right_boundary = scaled_width;               // room width = image width
    // -----------------------------------------------------------

    // Floor offset from the bottom of the image (in original pixels, then scaled)
    const float FLOOR_OFFSET = 145.0f * scale_factor;   // you can tune this
    ground_level  = scaled_height - FLOOR_OFFSET;
    ceiling_level = 50.0f;                              // ceiling is at Y = 50

    // Image placement – start exactly at the left boundary
    image_offset_x = 335.0f;

    // Vertical centering (should be 0 because TARGET_HEIGHT = 600, screen height)
    y_offset = (600.0f - scaled_height) / 2.0f;        // likely 0 if scaled to 600

    // Reposition the exit door relative to the new ground level
    exit_door = Interactable("exit_door", 100.0f, ground_level - 85.0f, 40.0f, 60.0f, "EXIT TO HALLWAY");

    write_line("World boundaries: left=" + std::to_string(world_left_boundary) +
               " right=" + std::to_string(world_right_boundary) +
               " ground=" + std::to_string(ground_level) +
               " ceiling=" + std::to_string(ceiling_level));
    write_line("Apartment level loaded successfully");
}

void Level1::unload()
{
    // Interactables are not pointers, so nothing special needed
}

void Level1::update(Player& player)
{
    // minimal – door already updates via check_interactions
}

void Level1::draw(const Player& player, const point_2d& camera_pos) const
{
    clear_screen(COLOR_BLACK);

    // Draw background image
    float image_world_x = world_left_boundary + image_offset_x;
    float draw_x = image_world_x - camera_pos.x;
    float draw_y = y_offset - camera_pos.y;
    drawing_options opts = option_scale_bmp(scale_factor, scale_factor);
    draw_bitmap(background, draw_x, draw_y, opts);

    // Draw exit door
    exit_door.draw(camera_pos, y_offset);

    if (show_boundaries)
        draw_boundaries(camera_pos);
}

void Level1::draw_boundaries(const point_2d& camera_pos) const
{
    auto wsx = [&](float world_x) { return world_x - camera_pos.x; };
    auto wsy = [&](float world_y) { return world_y - camera_pos.y + y_offset; };

    color fl_ceil = COLOR_RED;
    color wall    = COLOR_GREEN;

    // Floor
    float sf = wsy(ground_level);
    draw_line(fl_ceil, 0, sf, 800, sf);
    draw_text("FLOOR", fl_ceil, 10, sf - 20);

    // Ceiling
    float sc = wsy(ceiling_level);
    draw_line(fl_ceil, 0, sc, 800, sc);
    draw_text("CEILING", fl_ceil, 10, sc + 5);

    // Left wall
    float sl = wsx(world_left_boundary);
    if (sl >= -50 && sl <= 850) {
        draw_line(wall, sl, 0, sl, 600);
        draw_text("LEFT WALL", wall, sl + 5, 100);
    }

    // Right wall
    float sr = wsx(world_right_boundary);
    if (sr >= -50 && sr <= 850) {
        draw_line(wall, sr, 0, sr, 600);
        draw_text("RIGHT WALL", wall, sr - 80, 100);
    } else {
        draw_text("RIGHT WALL: " + std::to_string((int)world_right_boundary), wall, 600, 100);
    }
}

void Level1::check_boundaries(Player& player)
{
    point_2d pos = player.get_position();
    const float HALF_WIDTH = Player::HITBOX_WIDTH / 2.0f;

    // Left wall
    const float LEFT_WALL = world_left_boundary + HALF_WIDTH;
    if (pos.x < LEFT_WALL) pos.x = LEFT_WALL;

    // Right wall
    const float RIGHT_WALL = world_right_boundary - HALF_WIDTH;
    if (pos.x > RIGHT_WALL) pos.x = RIGHT_WALL;

    // Floor
    if (pos.y > ground_level) {
        pos.y = ground_level;
        if (!player.get_is_grounded() && player.get_state() == STATE_FALL)
            player.set_state(STATE_IDLE);
        player.set_grounded(true);
    }

    // Ceiling
    if (pos.y < ceiling_level) {
        pos.y = ceiling_level;
        player.stop_vertical_movement();
    }

    player.set_position(pos);
}

void Level1::check_interactions(const Player& player)
{
    door_triggered = exit_door.check_collision(player.get_position());
}