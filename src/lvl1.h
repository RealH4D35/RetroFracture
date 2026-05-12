#ifndef LVL1_H
#define LVL1_H

#include "splashkit.h"
#include "player.h"
#include "interactable.h"

/**
 * Level 1 - Apartment 101
 * Uses an image background with independent world boundaries.
 */
class Level1 {
private:
    bitmap background;                  // The apartment image
    float original_width, original_height;
    float scaled_width, scaled_height;
    float scale_factor;
    float y_offset;                     // vertical centering offset

    float world_left_boundary;          // left wall X
    float world_right_boundary;         // right wall X
    float ground_level;                 // floor Y
    float ceiling_level;                // ceiling Y

    float image_offset_x;               // where the left edge of the image sits relative to world_left_boundary

    Interactable exit_door;             // the door back to hallway
    bool door_triggered;

    bool show_boundaries;               // debug visualization toggle

public:
    Level1();

    void load();                                        // load image & set boundaries
    void unload();

    void update(Player& player);
    void draw(const Player& player, const point_2d& camera_pos) const;

    void check_boundaries(Player& player);
    void check_interactions(const Player& player);

    float get_ground_level() const { return ground_level; }
    float get_y_offset() const { return y_offset; }
    float get_world_left_boundary() const { return world_left_boundary; }
    float get_world_right_boundary() const { return world_right_boundary; }

    bool is_door_triggered() const { return door_triggered; }
    void reset_door() { door_triggered = false; }

    void set_show_boundaries(bool show) { show_boundaries = show; }
    bool get_show_boundaries() const { return show_boundaries; }

private:
    void draw_boundaries(const point_2d& camera_pos) const;
};

#endif