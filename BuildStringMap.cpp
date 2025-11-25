#include <bits/stdc++.h>

#include "Headers/Global.hpp"
#include "Headers/BuildStringMap.hpp"

using namespace std;

MapGenerator::MapGenerator()
{
    // Khởi tạo kích thước cho mapData
    mapData.resize(MAP_HEIGHT, vector<TileType>(MAP_WIDTH));

    std::random_device rd;
    
    rng.seed(rd());
}

bool MapGenerator::is_inside(short x, short y)
{
    return x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT;
}

// Kiểm tra các đường đi có liên thông không (Vẫn có tỉ lệ nhỏ sinh ra map lỗi không thể thắng)
// Sử dụng thuật toán loang (Tìm kiếm theo chiều rộng - BFS)
bool MapGenerator::is_connect()
{
    vector<vector<bool>> visited(MAP_HEIGHT, vector<bool>(MAP_WIDTH, false)); // Bảng đánh dấu ô đã thăm

    queue<pair<short, short>> q;

    // Tìm ô PATH đầu tiên để bát đầu loang
    bool found = false;

    for(unsigned short y = 0; y < MAP_HEIGHT && !found; y++)
    {
        for(unsigned short x = 0; x < MAP_WIDTH && !found; x++)
        {
            if(mapData[y][x] == PATH || mapData[y][x] == ENERGIZER)
            {
                q.push({x, y}); // Thêm vào hàng đợi để có thể loang tiếp

                visited[y][x] = true; // Đã thăm

                found = true; // Dừng tìm kiếm
            }
        }
    }

    // Đếm số ô PATH đã loang được
    unsigned short cnt = 0; 

    while(!q.empty())
    {
        auto [x, y] = q.front();

        q.pop();

        cnt++;

        short dx[4] = {1, -1, 0, 0};
        short dy[4] = {0, 0, 1, -1};

        for(unsigned short i = 0; i < 4; i++)
        {
            short nx = x + dx[i];
            short ny = y + dy[i];

            if(is_inside(nx, ny) && !visited[ny][nx] && (mapData[ny][nx] == PATH || mapData[ny][nx] == ENERGIZER))
            {
                visited[ny][nx] = true;

                q.push({nx, ny});
            }
        }
    }

    // Đếm tổng số ô PATH có trên map rồi so sánh với số ô PATH loang để kiểm tra xem đường có liên thông không?
    unsigned short total = 0;

    for(unsigned short y = 0; y < MAP_HEIGHT ; y++)
    {
        for(unsigned short x = 0; x < MAP_WIDTH; x++)
        {
            if(mapData[y][x] == PATH || mapData[y][x] == ENERGIZER)
            {
                total++;
            }
        }
    }

    return cnt == total;
}

void MapGenerator::carve_map(short x, short y)
{
    // Mảng 1 chiều để xáo trộn hướng đào
    unsigned short dirs[4] = {0, 1, 2, 3}; 

    stack<pair<short, short>> s;

    s.push({x , y});

    mapData[y][x] = PATH;

    // Ý tưởng: Chọn 1 ô ngẫu nhiên là tường cách 2 bước từ điểm ban đầu, đục ô đó và ô giữa thành đường đi
    // Sau đó bắt đầu đào tiếp từ vị trí mới đó
    short dx[4] = {0, 0, 2, -2};
    short dy[4] = {2, -2, 0, 0};

    while(!s.empty())
    {
        auto [cx, cy] = s.top();

        shuffle(dirs, dirs + 4, rng);

        bool found = false;

        for(unsigned short i = 0; i < 4; i++)
        {
            short nx = cx + dx[dirs[i]];
            short ny = cy + dy[dirs[i]];

            if(is_inside(nx, ny) && nx > 0 && nx <= MID_MAP_WIDTH && ny > 0 && ny < MAP_HEIGHT - 1 && mapData[ny][nx] == WALL)
            {
                // Đào tường giữa 2 ô
                mapData[ny - dy[dirs[i]] / 2][nx - dx[dirs[i]] / 2] = PATH;

                // Đào tường tại vị trí mới
                mapData[ny][nx] = PATH;

                s.push({nx, ny});

                found = true;

                // Đi tiếp từ ô mới
                break; 
            }
        }

        if(!found)
        {
            // Không còn hàng xóm nào, backtrack
            s.pop();
        }
    }
}

array<string, MAP_HEIGHT> MapGenerator::generate_string_map()
{
    array<string, MAP_HEIGHT> map_string;

    bool ok = false;

    while(!ok)
    {
        // Khởi tạo map
        for (unsigned short y = 0; y < MAP_HEIGHT; y++)
        {
            for (unsigned short x = 0; x < MAP_WIDTH; x++)
            {
                if((x == 0 || x == MAP_WIDTH - 1) && !(y == 0 || y == MAP_HEIGHT - 1))
                {
                    mapData[y][x] = VOID;
                }
                else
                {
                    mapData[y][x] = WALL;
                }
            }
        }

        // Đào đường hầm trái
        mapData[2][0] = WALL;
        mapData[1][1] = VOID;
        mapData[MAP_HEIGHT - 3][0] = WALL;
        mapData[MAP_HEIGHT - 2][1] = VOID;

        // Chạy DFS để "đào" nửa trái
        carve_map(2, 1);

        unsigned short energizers_placed = 0;
        while (energizers_placed < 3)
        {
            // Chỉ 1/4 map bên trái
            short cx = rand() % MID_MAP_WIDTH / 2; 
            short cy = rand() % MAP_HEIGHT;
            
            // Chỉ đặt ở ô PATH, không ở biên, không ở hầm
            if (mapData[cy][cx] == PATH && cy > 1 && cy < MAP_HEIGHT - 2 && cx > 0 && cy != MID_MAP_HEIGHT) 
            {
                mapData[cy][cx] = ENERGIZER;

                energizers_placed++;
            }
        }

        // Lấy đối xứng map sang phải, cột ở giữa xử lí riêng bên dưới
        for(unsigned short y = 0; y < MAP_HEIGHT; y++)
        {
            for(unsigned short x = 0; x < MID_MAP_WIDTH; x++)
            {
                mapData[y][MAP_WIDTH - 1 - x] = mapData[y][x];
            }
        }

        // Xây tường cho nhà
        for (unsigned short x = MID_MAP_WIDTH - 2; x <= MID_MAP_WIDTH + 2; x++)
        {
            mapData[MID_MAP_HEIGHT - 1][x] = WALL;

            mapData[MID_MAP_HEIGHT + 1][x] = WALL;
        }

        mapData[MID_MAP_HEIGHT][MID_MAP_WIDTH - 2] = WALL;
        mapData[MID_MAP_HEIGHT][MID_MAP_WIDTH + 2] = WALL;

        // Nhà ma phải có ma chứ :>
        mapData[MID_MAP_HEIGHT][MID_MAP_WIDTH - 1] = GHOSTPINK; 
        mapData[MID_MAP_HEIGHT][MID_MAP_WIDTH] = GHOSTBLUE;     
        mapData[MID_MAP_HEIGHT][MID_MAP_WIDTH + 1] = GHOSTORANGE;

        // Đảm bảo ma có đường ra 
        mapData[MID_MAP_HEIGHT - 1][MID_MAP_WIDTH] = PATH; 
        // Đảm bảo có lối đi ngay TRƯỚC cửa nhà ma
        mapData[MID_MAP_HEIGHT - 2][MID_MAP_WIDTH] = PATH;

        // Kiểm tra map xây đã hợp lệ chưa
        ok = is_connect();
    }

    // Đặt lại cửa và ma đỏ, pacman nữa
    mapData[MID_MAP_HEIGHT - 1][MID_MAP_WIDTH] = DOOR;
    mapData[MID_MAP_HEIGHT - 2][MID_MAP_WIDTH] = GHOSTRED;
    mapData[MID_MAP_HEIGHT + 3][MID_MAP_WIDTH] = PACMAN;

    for(unsigned short y = 0; y < MAP_HEIGHT; y++)
    {
        for(unsigned short x = 0; x < MAP_WIDTH; x++)
        {
            switch(mapData[y][x])
            {
                case WALL:
                {
                    map_string[y] += '#';

                    break;
                }     

                case PATH:
                {
                    map_string[y] += '.';

                    break;
                }           

                case DOOR:
                {
                    map_string[y] += '=';

                    break;
                }

                case GHOSTRED:
                {
                    map_string[y] += '0'; 

                    break;
                }
                
                case GHOSTPINK:
                {
                    map_string[y] += '1'; 

                    break;
                }

                case GHOSTBLUE:
                {
                    map_string[y] += '2'; 

                    break;
                }

                case GHOSTORANGE:
                {
                    map_string[y] += '3'; 

                    break;
                }

                case PACMAN:
                {
                    map_string[y] += 'P';

                    break;
                }

                case ENERGIZER:
                {
                    map_string[y] += 'o';

                    break;
                }

                case VOID:
                {
                    map_string[y] += ' ';

                    break;
                }
            }
        }
    }

    return map_string;
}

array<string, MAP_HEIGHT> MapGenerator::default_map()
{
    array<string, MAP_HEIGHT> map_string =
    {
        " ################### ",
		" #........#........# ",
		" #o##.###.#.###.##o# ",
		" #.................# ",
		" #.##.#.#####.#.##.# ",
		" #....#...#...#....# ",
		" ####.### # ###.#### ",
		"    #.#   0   #.#    ",
		"#####.# ##=## #.#####",
		"     .  #123#  .     ",
		"#####.# ##### #.#####",
		"    #.#       #.#    ",
		" ####.# ##### #.#### ",
		" #........#........# ",
		" #.##.###.#.###.##.# ",
		" #o.#.....P.....#.o# ",
		" ##.#.#.#####.#.#.## ",
		" #....#...#...#....# ",
		" #.######.#.######.# ",
		" #.................# ",
		" ################### "
    };

    return map_string;
}