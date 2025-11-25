#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/DrawText.hpp"

using namespace std;
using namespace sf;

void draw_text(bool i_center, unsigned short i_x, unsigned short i_y, const string& i_text, RenderWindow& i_window)
{
    short character_x = i_x;
    short character_y = i_y;
    
    Sprite character_sprite;

    Texture font_texture;

    font_texture.loadFromFile("Resources/Images/Font.png");

    unsigned short character_width = font_texture.getSize().x / 96;

    character_sprite.setTexture(font_texture);

    if(i_center == 1)
    {   
        // Tính tọa độ x (của kí tự đầu tiên câu đầu tiên) bằng cách lấy toàn bộ chiều rộng của màn hình trừ đi chiều rộng của câu đầu tiên, sau đó chia 2
        character_x = static_cast<short>(round(0.5f * (CELL_SIZE * MAP_WIDTH - character_width * i_text.substr(0, i_text.find_first_of('\n')).size())));

        // Tính tọa độ y (của kí tự đầu tiên câu đầu tiên) bằng cách lấy toàn bộ chiều cao của màn hình trừ đi chiều cao của toàn bộ các câu định in ra, sau đó chia 2
        character_y = static_cast<short>(round(0.5f * (CELL_SIZE * MAP_HEIGHT - FONT_HEIGHT * (1 + count(i_text.begin(), i_text.end(), '\n')))));
    }
    
    for(string::const_iterator a = i_text.begin(); a <= i_text.end(); a++)
    {
        if(*a == '\n')
        {
            // Nếu gặp kí tự xuống dòng thì đặt lại tọa độ x và y cho kí tự đầu tiên của dòng đó, ý tưởng tương tự như bên trên
            if(i_center == 1) 
            {
                character_x = static_cast<short>(round(0.5f * (CELL_SIZE * MAP_WIDTH - character_width * i_text.substr(1 + a - i_text.begin(), i_text.find_first_of('\n', 1 + a - i_text.begin()) - (1 + a - i_text.begin())).size())));
            }
            else
            {
                character_x = i_x;
            }
            
            character_y += FONT_HEIGHT;

            continue;
        }

        character_sprite.setPosition(character_x, character_y);

        character_sprite.setTextureRect(IntRect(character_width * (*a - 32), 0, character_width, FONT_HEIGHT));

        character_x += character_width;

        i_window.draw(character_sprite);
    }
}