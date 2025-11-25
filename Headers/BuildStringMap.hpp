#pragma once

enum TileType 
{
    WALL,
    PATH,
    DOOR,
    GHOSTRED,
    GHOSTPINK,
    GHOSTBLUE,
    GHOSTORANGE,
    PACMAN,
    ENERGIZER,
    VOID
};

class MapGenerator
{
private: 
    std::mt19937 rng; 

    std::vector<std::vector<TileType>> mapData;

    bool is_inside(short x, short y);

    bool is_connect();

    void carve_map(short x, short y);
public:
    MapGenerator();

    std::array<std::string, MAP_HEIGHT> generate_string_map();

    std::array<std::string, MAP_HEIGHT> default_map();
};