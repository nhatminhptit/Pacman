#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/SoundManager.hpp"
#include "Headers/ScoreManager.hpp"
#include "Headers/Pacman.hpp"
#include "Headers/Ghost.hpp"
#include "Headers/MapCollision.hpp"

using namespace std;
using namespace sf;

static SoundManager sound;

Ghost::Ghost(unsigned char i_id): 
    id(i_id),
    has_scored(0)
{

}

bool Ghost::pacman_collision(const Position& i_pacman_position)
{
    if(position.x > i_pacman_position.x - CELL_SIZE && position.x < i_pacman_position.x + CELL_SIZE)
    {
        if(position.y > i_pacman_position.y - CELL_SIZE && position.y < i_pacman_position.y + CELL_SIZE)
        {
            return 1; 
        }
    }

    return 0;
}

float Ghost::get_target_distance(unsigned char i_direction)
{
    short x = position.x;
	short y = position.y;

    switch (i_direction)
	{
		case 0:
		{
			x += GHOST_SPEED;

			break;
		}
		case 1:
		{
			y -= GHOST_SPEED;

			break;
		}
		case 2:
		{
			x -= GHOST_SPEED;

			break;
		}
		case 3:
		{
			y += GHOST_SPEED;

            break;
		}
	}

    return static_cast<float>(sqrt(pow(x - target.x, 2) + pow(y - target.y, 2)));
}

void Ghost::draw(bool i_flash, RenderWindow& i_window)
{
    unsigned short body_frame = animation_timer / GHOST_ANIMATION_SPEED;

    Sprite body, face;

    Texture texture;

    texture.loadFromFile("Resources/Images/Ghost" + to_string(CELL_SIZE) + ".png");

    body.setTexture(texture);

    body.setPosition(position.x, position.y);

    body.setTextureRect(IntRect(CELL_SIZE * body_frame, 0, CELL_SIZE, CELL_SIZE));

    face.setTexture(texture);

    face.setPosition(position.x, position.y);

    if(frightened_mode == 0) // Ma bình thường
    {
        switch(id)
        {
            case 0:
            {
                body.setColor(Color(255, 0, 0));

                break;
            }

            case 1:
            {
                body.setColor(Color(255, 182, 255));

                break;
            }

            case 2:
            {
                body.setColor(Color(0, 255, 255));

                break;
            }

            case 3:
            {
                body.setColor(Color(255, 182, 85));

                break;
            }
        }

        face.setTextureRect(IntRect(CELL_SIZE * direction, CELL_SIZE, CELL_SIZE, CELL_SIZE));

        i_window.draw(body);
    }
    else if(frightened_mode == 1) // Ma khi sợ
    {
        body.setColor(Color(36, 36, 255));

        face.setTextureRect(IntRect(4 * CELL_SIZE, CELL_SIZE, CELL_SIZE, CELL_SIZE));

        face.setColor(Color(255, 255, 255));

        if(i_flash == 1 && body_frame % 2 == 0)
        {
            body.setColor(Color(255, 255, 255));

            face.setColor(Color(255, 0, 0));
        }
        else{
            body.setColor(Color(36, 36, 255));

            face.setColor(Color(255, 255, 255));
        }

        i_window.draw(body);
    }
    else
    {
        face.setTextureRect(IntRect(CELL_SIZE * direction, 2 * CELL_SIZE, CELL_SIZE, CELL_SIZE));
    }

    i_window.draw(face);

    animation_timer = (animation_timer + 1) % (GHOST_ANIMATION_FRAMES * GHOST_ANIMATION_SPEED);
}


void Ghost::reset(const Position& i_home, const Position& i_home_exit)
{
    movement_mode = 0;

    use_door = (0 < id);

    direction = 0;

    frightened_mode = 0;
    
    frightened_speed_timer = 0;

    animation_timer = 0;

    home = i_home;

    home_exit = i_home_exit;

    target = i_home_exit;
}

void Ghost::switch_mode()
{
    movement_mode = 1 - movement_mode;
}

void Ghost::update_target(unsigned char i_pacman_direction, const Position& i_ghost_0_position, const Position& i_pacman_position)
{
    if(use_door == 1)
    {
        if(position == target)
        {
            if(target == home)
            {
                frightened_mode = 0;

                target = home_exit;

                has_scored = 0;
            }
            else if(target == home_exit)
            {
                use_door = 0;
            }
        }
    }
    else
    {
        if(movement_mode == 0)
        {
            switch(id)
            {
                case 0:
                {
                    target = {CELL_SIZE * (MAP_WIDTH - 1), 0}; // Góc trên bên phải

                    break;
                }

                case 1:
                {
                    target = {0, 0}; // Góc trên bên trái

                    break;
                }

                case 2:
                {
                    target = {CELL_SIZE * (MAP_WIDTH - 1), CELL_SIZE * (MAP_HEIGHT - 1)}; // Góc dưới bên phải

                    break;
                }

                case 3:
                {
                    target = {0, CELL_SIZE * (MAP_HEIGHT - 1)}; // Góc dưới bên trái

                    break;
                }
            }
        }
        else
        {
            switch(id)
            {
                case 0:
                {
                    target = i_pacman_position;

                    break;
                }

                case 1:
                {
                    target = i_pacman_position;

                    switch(i_pacman_direction)
                    {
                        case 0:
                        {
                            target.x += CELL_SIZE * GHOST_1_CHASE;

                            break;
                        }

                        case 1:
                        {
                            target.y -= CELL_SIZE * GHOST_1_CHASE;

                            break;
                        }

                        case 2:
                        {
                            target.x -= CELL_SIZE * GHOST_1_CHASE;

                            break;
                        }

                        case 3:
                        {
                            target.y += CELL_SIZE * GHOST_1_CHASE;

                            break;
                        }
                    }

                    break;
                }

                case 2:
                {
                    target = i_pacman_position;

                    switch(i_pacman_direction)
                    {
                        case 0:
                        {
                            target.x += CELL_SIZE * GHOST_2_CHASE;

                            break;
                        }

                        case 1:
                        {
                            target.y -= CELL_SIZE * GHOST_2_CHASE;

                            break;
                        }

                        case 2:
                        {
                            target.x -= CELL_SIZE * GHOST_2_CHASE;

                            break;
                        }

                        case 3:
                        {
                            target.y += CELL_SIZE * GHOST_2_CHASE;

                            break;
                        }
                    }

                    target.x += target.y - i_ghost_0_position.x;
                    target.y += target.y - i_ghost_0_position.y;

                    break;
                }

                case 3:
                {
                    if(sqrt(pow(position.x - i_pacman_position.x, 2) + pow(position.y - i_pacman_position.y, 2)) < CELL_SIZE * GHOST_3_CHASE)
                    {
                        target = {0, CELL_SIZE * (MAP_HEIGHT - 1)};
                    }
                    else
                    {
                        target = i_pacman_position;
                    }
                }
            }
        }
    }
}

void Ghost::update(unsigned short i_level, array<array<Cell, MAP_HEIGHT>, MAP_WIDTH>& i_map, Ghost& i_ghost_0, Pacman& i_pacman, ScoreManager& i_score)
{
    bool move = 0;

    unsigned short available_ways = 0;

    unsigned short speed = GHOST_SPEED;

    array<bool, 4> walls;

    if(frightened_mode == 0 && i_pacman.get_energizer_timer() == ENERGIZER_DURATION / pow(2, i_level))
    {
        frightened_mode = 1;

        frightened_speed_timer = GHOST_FRIGHTENED_SPEED;
    }
    else if(i_pacman.get_energizer_timer() == 0)
    {
        frightened_mode = 0;
    }

    if(frightened_mode == 2 && position.x % GHOST_ESCAPE_SPEED == 0 && position.y % GHOST_ESCAPE_SPEED == 0)
    {
        speed = GHOST_ESCAPE_SPEED;
    }

    update_target(i_pacman.get_direction(), i_ghost_0.get_position(), i_pacman.get_position());

    walls[0] = map_collision(0, use_door, speed + position.x, position.y, i_map, i_score);
	walls[1] = map_collision(0, use_door, position.x, position.y - speed, i_map, i_score);
	walls[2] = map_collision(0, use_door, position.x - speed, position.y, i_map, i_score);
	walls[3] = map_collision(0, use_door, position.x, speed + position.y, i_map, i_score);

    if(frightened_mode != 1)
    {
        unsigned char optimal_direction = 4;

        move = 1;

        for(unsigned char a = 0; a < 4; a++)
        {
            if((direction + 2) % 4 == a)
            {
                continue;
            }
            else if(walls[a] == 0)
            {
                if(optimal_direction == 4)
                {
                    optimal_direction = a;
                }

                available_ways++;

                if(get_target_distance(a) < get_target_distance(optimal_direction))
                {
                    optimal_direction = a;
                }
            }
        }

        if(available_ways >= 1)
        {
            direction = optimal_direction;
        }
        else
        {
            direction = (direction + 2) % 4;
        }
    }
    else
    {
        unsigned char random_direction = rand() % 4;

        if(frightened_speed_timer == 1)
        {
            move = 1;

            frightened_speed_timer = GHOST_FRIGHTENED_SPEED;

            for(unsigned char a = 0; a < 4; a++)
            {
                if((direction + 2) % 4 == a)
                {
                    continue;
                }
                else if(walls[a] == 0)
                {
                    available_ways++;
                }
            }

            if(available_ways >= 1)
            {
                while(walls[random_direction] == 1 || random_direction == (direction + 2) % 4)
                {
                    random_direction = rand() % 4;
                }

                direction = random_direction;
            }
            else
            {
                direction = (direction + 2) % 4;
            }
        }
        else 
        {
            frightened_speed_timer--;
        }
    }

    if(move == 1)
    {
        switch(direction)
        {
            case 0:
            {
                position.x += speed;

                break;
            }

            case 1:
            {
                position.y -= speed;

                break;
            }

            case 2:
            {
                position.x -= speed;

                break;
            }
            
            case 3:
            {
                position.y += speed;

                break;
            }
        }

        if(position.x <= -CELL_SIZE)
        {
            position.x = CELL_SIZE * MAP_WIDTH - speed;
        }
        else if(position.x >= CELL_SIZE * MAP_WIDTH)
        {
            position.x = -CELL_SIZE + speed;
        }
    }

    if(pacman_collision(i_pacman.get_position()) == 1)
    {
        if(frightened_mode == 0)
        {
            i_pacman.set_dead(1);
        }
        else
        {
            use_door = 1;

            target = home;

            frightened_mode = 2;
            
            if(has_scored == 0)
            {
                has_scored = 1;

                i_score.update(200);

                sound.playEatGhost();
            }
        }
    }
}