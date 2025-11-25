#pragma once
#include "Global.hpp"

class Character 
{
protected:
    Position position; // Vị trí hiện tại

    unsigned char direction; // 0 - Sang phải, 1 - Lên trên, 2 - Sang trái, 3 - Xuống dưới
public:
    Character():
        position({0, 0}),
        direction(0)
    {

    }

    // Lấy ra vị trí hiện tại của nhân vật
    Position get_position() const
    {
        return position; 
    }

    // Đặt vị trí hiện tại cho nhân vật
    void set_position(short i_x, short i_y)
    {
        position = {i_x, i_y};
    }    
};