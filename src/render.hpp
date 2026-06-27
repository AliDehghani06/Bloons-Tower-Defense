#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "game_map.hpp"
#include "player.hpp"
#include "button.hpp"
#include "ballon.hpp"
#include "tower.hpp"
#include "balloon_wave_manager.hpp"
#include "wave_configs.hpp"
#include <thread>
#include <memory>
#include <vector>

class Render
{
public:
    Render(CreateBoard &board, sf::RenderWindow &window, Player &player, sf::Font font_);
    void draw_board();
    void top_bar_details();
    void handle_dragging(sf::Event event);
    void balloons_move(sf::Clock &gameClock);
    void draw_all_items();
    void handle_mouse();
    void choose_tower(sf::Event event);
    void tower_action();
    bool show_menu();
    void check_lose();
    void check_win();
    void task1();
    void task2();
    void task3();
    void run();

private:
    Player *player_;
    sf::RenderWindow *game_window;
    CreateBoard *game_board;
    const std::vector<std::vector<char>> &game_map;
    std::shared_ptr<SharedBalloonQueue> balloonQueue_;
    sf::RectangleShape topBar;
    sf::RectangleShape rightPanel;
    sf::Text topText;
    sf::Font font;
    Button NormalButton;
    Button IceButton;
    Button BombButton;
    sf::Texture normalTowerTexture;
    sf::Texture iceTowerTexture;
    sf::Texture bombTowerTexture;
    sf::Sprite selected_tower_sprite;
    TowerType selected_tower_type;
    std::shared_ptr<Tower> selectedTower = nullptr;

    sf::Music backgroundMusic;

    sf::SoundBuffer towerPlacedBuffer;
    sf::Sound towerPlacedSound;

    bool isDragging = false;
};
