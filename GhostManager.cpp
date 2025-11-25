#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/ScoreManager.hpp"
#include "Headers/Pacman.hpp"
#include "Headers/Ghost.hpp"
#include "Headers/GhostManager.hpp"

using namespace std;
using namespace sf;

GhostManager::GhostManager(): 
    current_wave(0),
    wave_timer(LONG_SCATTER_DURATION),
    ghosts({Ghost(0) , Ghost(1), Ghost(2), Ghost(3)})
{

}

void GhostManager::draw(bool i_flash, RenderWindow& i_window)
{
    for(Ghost& ghost : ghosts)
    {
        ghost.draw(i_flash, i_window);
    }
}

void GhostManager::reset(unsigned char i_level, const array<Position, 4>& i_ghost_position)
{
    current_wave = 0;

    wave_timer = static_cast<unsigned short>(LONG_SCATTER_DURATION / pow(2, i_level));

    for(unsigned char i = 0; i < 4; i++)
    {
        ghosts[i].set_position(i_ghost_position[i].x, i_ghost_position[i].y);
    }

    for(Ghost& ghost : ghosts)
    {
        ghost.reset(ghosts[2].get_position(), ghosts[0].get_position());
    }

}

void GhostManager::update(unsigned char i_level, array<array<Cell, MAP_WIDTH>, MAP_HEIGHT>& i_map, Pacman& i_pacman, ScoreManager& i_score)
{
    if(i_pacman.get_energizer_timer() == 0)
    {
        if(wave_timer == 0)
        {
            if(current_wave < 7)
            {
                current_wave++;

                for(Ghost& ghost : ghosts)
                {
                    ghost.switch_mode();
                }
            }

            if(current_wave % 2 == 1)
            {
                wave_timer = CHASE_DURATION;
            }
            else if(current_wave == 2)
            {
                wave_timer = static_cast<unsigned short>(LONG_SCATTER_DURATION / pow(2, i_level));
            }
            else
            {
                wave_timer = static_cast<unsigned short>(SHORT_SCATTER_DURATION / pow(2, i_level));
            }
        }
        else
        {
            wave_timer--;
        }
    }

    for(Ghost& ghost : ghosts)
    {
        ghost.update(i_level, i_map, ghosts[0], i_pacman, i_score);
    }
}