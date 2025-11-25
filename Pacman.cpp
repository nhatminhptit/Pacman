#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/SoundManager.hpp"
#include "Headers/ScoreManager.hpp"
#include "Headers/Pacman.hpp"
#include "Headers/MapCollision.hpp"

using namespace std;
using namespace sf;

static SoundManager sound;

Pacman::Pacman():
    animation_over(0),
    dead(0),
    lives(3),
    energizer_timer(0)
{

}

bool Pacman::get_animation_over()
{
    return animation_over;
}

bool Pacman::get_dead()
{
    return dead;
}

unsigned char Pacman::get_direction()
{
    return direction;
}

unsigned short Pacman::get_energizer_timer()
{
    return energizer_timer;
}

unsigned short Pacman::get_lives()
{
    return lives;
}

void Pacman::reset_lives()
{
    lives = 3;
}

void Pacman::lose_life()
{
    lives--;
}

void Pacman::draw(bool i_victory, RenderWindow& i_window)
{
    unsigned short frame = static_cast<unsigned short>(floor(animation_timer / static_cast<float>(PACMAN_ANIMATION_SPEED)));

    Sprite sprite;

    Texture texture;

    sprite.setPosition(position.x, position.y);

    if(dead == 1 || i_victory == 1)
    {
        if(animation_timer < PACMAN_DEATH_FRAMES * PACMAN_ANIMATION_SPEED)
        {
            animation_timer++;

            texture.loadFromFile("Resources/Images/PacmanDeath" + to_string(CELL_SIZE) + ".png");

			sprite.setTexture(texture);

			sprite.setTextureRect(IntRect(CELL_SIZE * frame, 0, CELL_SIZE, CELL_SIZE));

			i_window.draw(sprite);
        }
        else
        {
            animation_over = 1;
        }
    }
    else
    {
        texture.loadFromFile("Resources/Images/Pacman" + to_string(CELL_SIZE) + ".png");

		sprite.setTexture(texture);

		sprite.setTextureRect(IntRect(CELL_SIZE * frame, CELL_SIZE * direction, CELL_SIZE, CELL_SIZE));

		i_window.draw(sprite);

		animation_timer = (1 + animation_timer) % (PACMAN_ANIMATION_FRAMES * PACMAN_ANIMATION_SPEED);
    }
}

void Pacman::reset()
{
    animation_over = 0;

    dead = 0;

    direction = 0;

    animation_timer = 0;

    energizer_timer = 0;
}

void Pacman::set_animation_timer(unsigned short i_animation_timer)
{
    animation_timer = i_animation_timer;
}

void Pacman::set_dead(bool i_dead)
{
    dead = i_dead;

    if(dead == 1)
    {
        sound.playDie();

        animation_timer = 0;
    }
}

void Pacman::update(unsigned short i_level, array<array<Cell, MAP_HEIGHT>, MAP_WIDTH>& i_map, ScoreManager& i_score)
{
    array<bool, 4> walls;
    
    walls[0] = map_collision(0, 0, position.x + PACMAN_SPEED, position.y, i_map, i_score);
	walls[1] = map_collision(0, 0, position.x, position.y - PACMAN_SPEED, i_map, i_score);
	walls[2] = map_collision(0, 0, position.x - PACMAN_SPEED, position.y, i_map, i_score);
	walls[3] = map_collision(0, 0, position.x, position.y + PACMAN_SPEED, i_map, i_score);

    if(Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
    {
        if(walls[0] == 0)
        {
            direction = 0;
        }
    }

    if(Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W))
    {
        if(walls[1] == 0)
        {
            direction = 1;
        }
    }

    if(Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
    {
        if(walls[2] == 0)
        {
            direction = 2;
        }
    }

    if(Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S))
    {
        if(walls[3] == 0)
        {
            direction = 3;
        }
    }

    if(walls[direction] == 0)
    {
        switch(direction)
        {
            case 0:
            {
                position.x += PACMAN_SPEED;

                break;
            }

            case 1:
            {
                position.y -= PACMAN_SPEED;

                break;
            }

            case 2:
            {
                position.x -= PACMAN_SPEED;

                break;
            }

            case 3:
            {
                position.y += PACMAN_SPEED;

                break;
            }
        }
    }

    if(position.x <= -CELL_SIZE)
    {
        position.x = CELL_SIZE * MAP_WIDTH - PACMAN_SPEED;
    }
    else if(position.x >= CELL_SIZE * MAP_WIDTH)
    {
        position.x = -CELL_SIZE + PACMAN_SPEED;
    }

    if(map_collision(1, 0, position.x, position.y, i_map, i_score) == 1)
    {
        energizer_timer = static_cast<unsigned short>(ENERGIZER_DURATION / pow(2, i_level));
    }
    else
    {
        energizer_timer = max(0, energizer_timer - 1);
    }
}
