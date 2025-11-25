#pragma once
#include "Character.hpp"

class Ghost : public Character
{
private:
    bool movement_mode; // 0 - Scatter, 1 - Chase

    bool use_door;

    bool has_scored;

    unsigned char frightened_mode; // 0 - Bình thường, 1 - Sợ, 2 - Bị ăn

    unsigned short frightened_speed_timer;

    unsigned char id; // 0 - Red, 1 - Pink, 2 - Blue, 3 - Orange

    unsigned short animation_timer;

    Position home;

    Position home_exit;

    Position target;
public:
    Ghost(unsigned char i_id);

    bool pacman_collision(const Position& i_pacman_position);

    float get_target_distance(unsigned char i_direction);

    void draw(bool i_flash, sf::RenderWindow& i_window);

    void reset(const Position& i_home, const Position& i_home_exit);

    void switch_mode();

    void update_target(unsigned char i_pacman_direction, const Position& i_ghost_0_position, const Position& i_pacman_position);

    void update(unsigned short i_level, std::array<std::array<Cell, MAP_HEIGHT>, MAP_WIDTH>& i_map, Ghost& i_ghost_0, Pacman& i_pacman, ScoreManager& i_score);
};