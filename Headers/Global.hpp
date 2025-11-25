#pragma once

constexpr unsigned short CELL_SIZE = 16; // Kích cỡ 1 ô là 16 pixel

constexpr unsigned short FONT_HEIGHT = 16; // Chiều cao phông chữ là 16px

constexpr unsigned short GHOST_1_CHASE = 4; // Số ô trước mặt pacman mà ma hồng đặt làm target là 4

constexpr unsigned short GHOST_2_CHASE = 2; // Số ô trước mặt pacman mà ma xanh sẽ dùng để tính toán mục tiêu

constexpr unsigned short GHOST_3_CHASE = 4; // Nếu khoảng cách giữa ma cam và pacman nhỏ hơn 4 ô, nó sẽ chuyển qua chế độ Scatter

constexpr unsigned short GHOST_ANIMATION_FRAMES = 6; // Số frame để biểu diễn 1 con ma (Ma có 6 hình lắc lư)

constexpr unsigned short GHOST_ANIMATION_SPEED = 4; // Tốc độ đổi hình của ma, cứ mỗi 4 frame lặp lại sẽ chuyển qua khung mới

constexpr unsigned short GHOST_ESCAPE_SPEED = 4; // Tốc độ của ma về nhà sau khi bị pacman “ăn”, mỗi frame di chuyển 4px

constexpr unsigned short GHOST_FRIGHTENED_SPEED = 3; // Tốc độ của ma trong trạng thái sợ, mỗi 3 frame di chuyển 1 lần và bằng 1px, tức là bằng 1/3 tốc độ khi bình thường

constexpr unsigned short GHOST_SPEED = 1; // Tốc độ bình thường của ma, 1 frame di chuyển 1px

constexpr unsigned short MAP_HEIGHT = 21; // Map cao 21 ô

constexpr unsigned short MAP_WIDTH = 21; // Map rộng 21 ô

constexpr unsigned short MID_MAP_HEIGHT = MAP_HEIGHT / 2; // Vị trí giữa map theo chiều cao

constexpr unsigned short MID_MAP_WIDTH = MAP_WIDTH / 2; // Vị trí giữa map theo chiều rộng

constexpr unsigned short PACMAN_ANIMATION_FRAMES = 6; // Số frame để biểu diễn pacman (pacman có 6 hình đóng mở miệng)

constexpr unsigned short PACMAN_ANIMATION_SPEED = 4; // Tốc độ đổi hình của pacman, cứ mỗi 4 frame lặp lại sẽ chuyển qua khung mới

constexpr unsigned short PACMAN_DEATH_FRAMES = 12; // Số frame để biểu diễn pacman chết

constexpr unsigned short PACMAN_SPEED = 2; // Tốc độ của pacman, mỗi frame di chuyển 2px

constexpr unsigned short SCREEN_RESIZE = 2; // Hệ số phóng to cửa sổ trò chơi

constexpr unsigned short CHASE_DURATION = 1024; // Số frame ma trong trạng thái truy đuổi

constexpr unsigned short ENERGIZER_DURATION = 512; // Số frame pacman được energized

constexpr unsigned short FRAME_DURATION = 16667; // Thời lượng của 1 frame = 1/60 s = 16667 μs

constexpr unsigned short GHOST_FLASH_START = 64; // Nếu bộ đếm tgian (frame) còn lại của pacman trong trạng thái energized nhỏ hơn hoặc bằng gtri này, ma sẽ bắt đầu nhấp nháy

constexpr unsigned short LONG_SCATTER_DURATION = 512; // Số frame ma trong chế độ Scatter dài

constexpr unsigned short SHORT_SCATTER_DURATION = 256; // Số frame ma trong chế độ Scatter ngắn

enum Cell{ // 1 ô của map đã được chuyển đổi (0 – Door, / 1 – Empty / 2 – Energized / 3 – Pellet / 4 – Wall)
    Door,
	Empty,
	Energizer,
	Pellet,
	Wall
};

struct Position{ // Vị trí của đối tượng, có sử dụng nạp chồng toán tử để so sánh 2 vị trí
    short x;
	short y;

	bool operator == (const Position& i_position)
	{
		return this->x == i_position.x && this->y == i_position.y;
	}
};
