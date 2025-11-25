#pragma once
#include "Character.hpp"

class Pacman : public Character
{
private:
    bool animation_over;

    bool dead;

    unsigned short lives;

    unsigned short animation_timer;

    unsigned short energizer_timer;
public:
    Pacman();

    bool get_animation_over();

    bool get_dead();

    unsigned char get_direction();

    unsigned short get_energizer_timer();

    unsigned short get_lives();

    void reset_lives();

    void lose_life();

    void draw(bool i_victory, sf::RenderWindow& i_window);

    void reset();

    void set_animation_timer(unsigned short i_animation_timer);

    void set_dead(bool i_dead);

    void update(unsigned short i_level, std::array<std::array<Cell, MAP_HEIGHT>, MAP_WIDTH>& i_map, ScoreManager& i_score);
};