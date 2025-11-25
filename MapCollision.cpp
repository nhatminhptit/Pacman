#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/SoundManager.hpp"
#include "Headers/ScoreManager.hpp"
#include "Headers/MapCollision.hpp"

using namespace std;

static SoundManager sound;

bool map_collision(bool i_collect_pellets, bool i_use_door, short i_x, short i_y, array<array<Cell, MAP_HEIGHT>, MAP_WIDTH>& i_map, ScoreManager& i_score)
{
    bool output = 0;

    float cell_x = i_x / static_cast<float>(CELL_SIZE);
    float cell_y = i_y / static_cast<float>(CELL_SIZE);

    for(unsigned char a = 0; a < 4; a++)
    {
        short x = 0;
        short y = 0;

        switch(a)
        {
            case 0: // Ô phía trên bên trái
            {
                x = static_cast<short>(floor(cell_x));
				y = static_cast<short>(floor(cell_y));

				break;
            }

            case 1: // Ô phía trên bên phải
            {
                x = static_cast<short>(ceil(cell_x));
				y = static_cast<short>(floor(cell_y));

				break;
            }

            case 2: // Ô phía dưới bên trái
            {
                x = static_cast<short>(floor(cell_x));
				y = static_cast<short>(ceil(cell_y));

				break;
            }

            case 3: // Ô phía dưới bên phải
            {
                x = static_cast<short>(ceil(cell_x));
				y = static_cast<short>(ceil(cell_y));

				break;
            }
        }

        if(x >= 0 && x < MAP_WIDTH && y >=0 && y < MAP_HEIGHT)
        {
            if(i_collect_pellets == 0) 
            {
                // Chỉ kiểm tra tường, với output = 1 thì là tường, output = 0 thì không phải. 
                // Trường hợp ô đó là cửa sẽ coi là tường nếu không có khả năng sử dụng cửa
                if(i_map[x][y] == Cell::Wall)
                {
                    output = 1;
                }
                else if(i_map[x][y] == Cell::Door && i_use_door == 0)
                {
                    output = 1;
                }
            }
            else
            {   
                // Chỉ kiểm tra các hạt, với output = 1 sẽ nhận biết ăn được energizer, output = 0 thì chỉ là pellet
                if(i_map[x][y] == Cell::Energizer)
                {
                    i_map[x][y] = Cell::Empty;

                    output = 1;

                    sound.playEatEnergizer();

                    i_score.update(50);
                }
                else if(i_map[x][y] == Cell::Pellet)
                {
                    i_map[x][y] = Cell::Empty;

                    sound.playEatDot();

                    i_score.update(10);
                }
            }
        }
    }

    return output;
}