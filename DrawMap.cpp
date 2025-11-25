#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/DrawMap.hpp"

using namespace std;
using namespace sf;

void draw_map(const array<array<Cell, MAP_HEIGHT>, MAP_WIDTH>&  i_map, RenderWindow& i_window)
{
    Sprite sprite;

    Texture texture;

    texture.loadFromFile("Resources/Images/Map" + to_string(CELL_SIZE) + ".png");

    sprite.setTexture(texture);

    for(unsigned char a = 0; a < MAP_WIDTH; a++)
    {
        for(unsigned char b = 0; b < MAP_HEIGHT; b++)
        {
            sprite.setPosition(static_cast<float>(CELL_SIZE * a), static_cast<float>(CELL_SIZE * b));

            switch(i_map[a][b])
            {
                case Cell::Door:
                {
                    sprite.setTextureRect(IntRect(2 * CELL_SIZE, CELL_SIZE, CELL_SIZE, CELL_SIZE));

                    i_window.draw(sprite);

                    break;
                }

                case Cell::Energizer:
                {
                    sprite.setTextureRect(IntRect(CELL_SIZE, CELL_SIZE, CELL_SIZE, CELL_SIZE));

                    i_window.draw(sprite);

                    break;
                }

                case Cell::Pellet:
                {
                    sprite.setTextureRect(IntRect(0, CELL_SIZE, CELL_SIZE, CELL_SIZE));

                    i_window.draw(sprite);

                    break;
                }

                case Cell::Wall:
                {
                    // Vẽ tường hợp lí dựa trên 4 bit nhị phân
                    bool down = 0;
                    bool left = 0;
                    bool right = 0;
                    bool up = 0;

                    if(b < MAP_HEIGHT - 1)
                    {
                        if(i_map[a][b + 1] == Cell::Wall)
                        {
                            down = 1;
                        } 
                    }

                    if(0 < a)
                    {
                        if(i_map[a - 1][b] == Cell::Wall)
                        {
                            left = 1;
                        }
                    }
                    else 
                    {
                        left = 1;
                    }

                    if(a < MAP_WIDTH - 1)
                    {
                        if(i_map[a + 1][b] == Cell::Wall)
                        {
                            right = 1;
                        }
                    }
                    else 
                    {
                        right = 1;
                    }

                    if(0 < b)
                    {
                        if(i_map[a][b - 1]== Cell::Wall)
                        {
                            up = 1;
                        } 
                    }

                    sprite.setTextureRect(IntRect(CELL_SIZE * (down + 2 * (left + 2 * (right + 2 * up))), 0, CELL_SIZE, CELL_SIZE));

                    i_window.draw(sprite);
                }
            }
        }
    }
}
