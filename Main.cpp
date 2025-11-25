#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/SoundManager.hpp"
#include "Headers/ScoreManager.hpp"
#include "Headers/DrawText.hpp"
#include "Headers/MapCollision.hpp"
#include "Headers/Pacman.hpp"
#include "Headers/Ghost.hpp"
#include "Headers/GhostManager.hpp"
#include "Headers/ConvertSketch.hpp"
#include "Headers/BuildStringMap.hpp"
#include "Headers/DrawMap.hpp"

using namespace std;
using namespace sf;

//Giai đoạn Game
enum GameState{
	MainMenu,
	EnteringName,
	Leaderboard,
	Tutorial,
	Ready,
	Playing,
	Paused,
	Restart,
	GameOver
};

//Vị trí các nút bấm trong menu 
FloatRect play_button_rect(152, 128, 32, 16);
FloatRect leaderboard_button_rect(124, 160, 88, 16);
FloatRect tutorial_button_rect(136, 192, 64, 16);

// Khởi tạo
bool game_won;

unsigned char level;

unsigned lag = 0; // Sử dụng để tạo framerate độc lập, không phụ thuộc vào việc chạy code nhanh chậm của máy

string player_name;

SoundManager sound;
    
array<string, MAP_HEIGHT> map_sketch;

MapGenerator build_map;

// Ta sử dụng ma trận chuyển vị để hợp nhất hóa việc di chuyển với hệ tọa độ x, y
array<array<Cell, MAP_HEIGHT>, MAP_WIDTH> mapp;        
	
ScoreManager score;

array<Position, 4> ghost_positions;
 
GhostManager ghost_manager;

Pacman pacman;

Event event;

RenderWindow window(VideoMode(CELL_SIZE * MAP_WIDTH * SCREEN_RESIZE, (FONT_HEIGHT + CELL_SIZE * MAP_HEIGHT) * SCREEN_RESIZE), "PACMAN - C++ Nhom 21", Style::Close);

Sprite menu_sprite;

Texture menu_texture;

// Bộ đồng hồ cho việc cài đặt FPS cố định
chrono::time_point<chrono::steady_clock> previous_time;

// Bộ đồng hồ cho việc ready start
chrono::time_point<chrono::steady_clock> ready_start_time;

GameState state = MainMenu;





int main()
{
	window.setView(View(FloatRect(0, 0, CELL_SIZE * MAP_WIDTH, FONT_HEIGHT + CELL_SIZE * MAP_HEIGHT)));

	menu_texture.loadFromFile("Resources/Images/Menu_background.png");

	menu_sprite.setTexture(menu_texture);

	previous_time = chrono::steady_clock::now();

	sound.playBackGroundMusic();

// Khối xử lí sự kiện
	while(window.isOpen() == 1)
	{
		while(window.pollEvent(event))
		{	
			if(event.type == Event::Closed)
			{
				window.close();
			}

			if(event.type == Event::MouseButtonPressed && state == MainMenu)
			{
				if(event.mouseButton.button == Mouse::Left)
				{
					// Lấy tọa độ chuột (theo pixel của cái window)
					Vector2i pixel_position = Mouse::getPosition(window);

					//Chuyển đổi sang tọa độ logic của game do dùng setView
					Vector2f world_position = window.mapPixelToCoords(pixel_position);

					if(play_button_rect.contains(world_position))
					{
						state = EnteringName;

						player_name = "";
					}

					if(leaderboard_button_rect.contains(world_position))
					{
						state = Leaderboard;
					}

					if(tutorial_button_rect.contains(world_position))
					{
						state = Tutorial;
					}
				}
			}

			if(event.type == Event::TextEntered && state == EnteringName)
			{
				if(event.text.unicode == '\b')
				{
					if(player_name.size() > 0)
					{
						player_name.pop_back();
					}
				}	
				else if(event.text.unicode >= 32 && event.text.unicode <= 126 && event.text.unicode != ' ')
				{
					if (player_name.size() < 10)
					{
						player_name += static_cast<char>(event.text.unicode);
					}		
				}
			}

			if(event.type == Event::KeyPressed)
			{
				if(event.key.code == Keyboard::Escape)
				{
					switch(state)
					{
						case EnteringName:
						{
							state = MainMenu;

							break;
						}

						case Tutorial:
						{
							state = MainMenu;

							break;
						}

						case Leaderboard:
						{
							state = MainMenu;

							break;
						}

						case Playing:
						{
							sound.stopSound();

							state = Paused;

							break;
						}

						case Paused:
						{
							state = Playing;

							break;
						}

						case GameOver:
						{
							sound.playBackGroundMusic();

							state = MainMenu;

							break;
						}
					}
				}

				if(event.key.code == Keyboard::Enter)
				{
					if(state == EnteringName)
					{
						if(player_name.size() <= 10 && player_name != "")
						{
							game_won = 0;

							level = 0;

							score.reset();

							map_sketch = build_map.default_map();

							mapp = convert_sketch(map_sketch, ghost_positions, pacman);

							pacman.reset();

							ghost_manager.reset(level, ghost_positions);

							sound.stopSound();

							sound.playIntro();
							
							ready_start_time = chrono::steady_clock::now();
						
							state = Ready;
						}						
					}

					if(state == GameOver)
					{
						sound.stopSound();

						state = Restart;
					}
				}
			}
		}

		unsigned delta_time = chrono::duration_cast<chrono::microseconds>(chrono::steady_clock::now() - previous_time).count();

		lag += delta_time;

		previous_time += chrono::microseconds(delta_time);

		while(lag >= FRAME_DURATION)
		{
			lag -= FRAME_DURATION;

// Khối update logic cho game
			unsigned elapsed; // Khoảng thời gian chờ

			switch(state)
			{
				case Ready:
				{
					elapsed = chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now() - ready_start_time).count();

					if(elapsed >= 4)
					{
						state = Playing;
					}

					break;
				}

				case Playing:
				{
					if(game_won == 0 && pacman.get_dead() == 0)
					{
						game_won = 1;

						pacman.update(level, mapp, score);

						ghost_manager.update(level, mapp, pacman, score);

						for(auto &x : mapp)
						{
							for(auto &y : x)
							{
								// Duyệt lại map, nếu còn hạt thì chưa thắng được
								if(y == Cell::Pellet || y == Cell::Energizer)
								{
									game_won = 0;

									break;
								}
							}

							// Nếu đã phát hiện còn hạt theo trục y rồi thì không cần kiểm tra tiếp
							if(game_won == 0)
							{
								break;
							}
						}

						if(game_won)
						{
							pacman.set_animation_timer(0);

							sound.playWin();
						}
					}	

					if(pacman.get_animation_over() == 1)
					{
						if(pacman.get_dead())
						{
							pacman.lose_life();
						}

                        if (pacman.get_lives() == 0 || game_won == 1)
                        {
                            state = GameOver;
                        }
                        else
                        {                    
                            pacman.reset();

                            ghost_manager.reset(level, ghost_positions); 
                        }
					}					

					break;
				}					

				case Restart:
				{			
					game_won = 0;

					if(pacman.get_dead())
					{
						level = 0;

						pacman.reset_lives();

						score.reset();
					}
					else
					{		
						level++;								
					}

					if(level % 2 == 1)
					{
						map_sketch = build_map.generate_string_map();
					}
					else
					{
						map_sketch = build_map.default_map();
					}

					mapp = convert_sketch(map_sketch, ghost_positions, pacman);

					pacman.reset();

					ghost_manager.reset(level, ghost_positions);

					state = Playing;

					break;
				}

				case GameOver:
				{
					if(score.get_saved() == 0 && game_won == 0)
					{
						score.add_score(score.get_current_score(), player_name);

						score.save_leaderboard();

						score.set_saved(1);
					}
										
					break;
				}
			}

// Khối vẽ			
			window.clear();

			switch(state)
			{
				case MainMenu:
				{	
					window.draw(menu_sprite);

					draw_text(1, 0, 0, "PLAY\n\nLEADERBOARD\n\nTUTORIAL", window);
					
					break;
				}

				case EnteringName:
				{
					draw_text(1, 0, 0, "Enter your name:\n(No more than 10 characters)\n\n" + player_name + "\n\nPress Enter to play!", window);

					break;
				}

				case Tutorial:
				{
					draw_text(1, 0, 0, "INSTRUCTIONS\n\nUse W,A,S,D or Arrow Keys to move.\nEat all the pellets to pass the level.\nEat the large pellets to eat ghosts.\n\nPress ESC to go back!", window);

					break;
				}

				case Leaderboard:
				{
					string leaderboard_text = "LEADERBOARD\n\n";

					const auto& leaderboard_data = score.get_leaderboard();

					unsigned rank = 1;

					for(const auto& entry : leaderboard_data)
					{
						leaderboard_text += to_string(rank) + "." + entry.second + " " + to_string(entry.first) + "\n\n";

						rank++;
					}

					leaderboard_text += "Press ESC to go back!";

					draw_text(1, 0, 0, leaderboard_text, window);

					break;
				}

				case Ready:
				{			
					draw_map(mapp, window);

					pacman.draw(game_won, window);

					ghost_manager.draw(0, window);

					RectangleShape overlay(Vector2f(window.getSize().x, window.getSize().y));

					overlay.setFillColor(Color(0, 0, 0, 200));

					window.draw(overlay);

					draw_text(1, 0, 0, "READY!!!!\n\n" + to_string(4 - elapsed), window);

					break;
				}

				case Playing:
				{
					if(game_won == 0 && pacman.get_dead() == 0)
					{
						draw_map(mapp, window);

						draw_text(0, CELL_SIZE, CELL_SIZE * MAP_HEIGHT, "Level: " + to_string(level + 1), window);

						draw_text(0, CELL_SIZE * 8, CELL_SIZE * MAP_HEIGHT, "Lives: " + to_string(pacman.get_lives()), window);

						draw_text(0, MAP_WIDTH * (CELL_SIZE - 5), CELL_SIZE * MAP_HEIGHT, "Score: " + to_string(score.get_current_score()), window);

						ghost_manager.draw(pacman.get_energizer_timer() <= GHOST_FLASH_START, window);
					}

					pacman.draw(game_won, window);

					break;
				}

				case Paused:
				{	
					draw_map(mapp, window);

					pacman.draw(game_won, window);

					ghost_manager.draw(0, window);

					RectangleShape overlay(Vector2f(window.getSize().x, window.getSize().y));

					overlay.setFillColor(Color(0, 0, 0, 200));

					window.draw(overlay);

					draw_text(1, 0, 0, "PAUSED\n\nPress ESC to continue!\n\nLevel: " + to_string(level + 1) + "       " + "Score: " + to_string(score.get_current_score()), window);

					break;
				}

				case GameOver:
				{
					if(game_won)
					{
						draw_text(1, 0, 0, "NEXT LEVEL!\n\nYour score: " + to_string(score.get_current_score()), window);
					}
					else
					{
						draw_text(1, 0, 0, "GAME OVER :<\n\nYour score: " + to_string(score.get_current_score()), window);
					}
										
					break;
				}
			}

			window.display();
		}
	}

	return 0;
}