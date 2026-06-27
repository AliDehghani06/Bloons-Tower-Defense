#include "render.hpp"
#include <iostream>
#include <memory>
#include <algorithm>

Render::Render(CreateBoard &board, sf::RenderWindow &window, Player &player, sf::Font font_)
    : player_(&player),
      game_window(&window),
      game_board(&board),
      game_map(board.get_map()),
      font(font_),
      NormalButton({1080 * 0.82f, 720 * 0.13f}, {200, 70}, "NORMAL", font_),
      IceButton({1080 * 0.82f, 720 * 0.36f}, {200, 70}, "ICE", font_),
      BombButton({1080 * 0.82f, 720 * 0.59f}, {200, 70}, "BOMB", font_)
{
    balloonQueue_ = std::make_shared<SharedBalloonQueue>();
    if (!normalTowerTexture.loadFromFile("assets/sprites/normal_shooter1.png") ||
        !iceTowerTexture.loadFromFile("assets/sprites/ice_shooter1.png") ||
        !bombTowerTexture.loadFromFile("assets/sprites/cannon1.png"))
    {
        std::cerr << "Error loading tower textures!" << std::endl;
    }

    if (!backgroundMusic.openFromFile("assets/sounds/background_music.mp3"))
    {
        std::cerr << "Failed to load background music!\n";
    }
    else
    {
        backgroundMusic.setLoop(true);
        backgroundMusic.setVolume(50);
        backgroundMusic.play();
    }
}

void Render::draw_board()
{
    int window_width = game_board->get_window_width();
    int window_height = game_board->get_window_height();

    topBar.setSize(sf::Vector2f(window_width, window_height * 0.1f));
    topBar.setFillColor(sf::Color(25, 42, 86));
    topBar.setPosition(0, 0);

    rightPanel.setSize(sf::Vector2f(window_width * 0.2f, window_height));
    rightPanel.setFillColor(sf::Color(173, 216, 230));
    rightPanel.setPosition(window_width * 0.8f, 0);
}

void Render::top_bar_details()
{
    topText.setFont(font);
    topText.setCharacterSize(40);
    topText.setFillColor(sf::Color(255, 105, 180));
    topText.setPosition(20, 10);
    topText.setString("Health : " + std::to_string(player_->get_health()) +
                      "        Money : " + std::to_string(player_->get_money()) +
                      "                                    Round " +
                      std::to_string(player_->get_round()));
}

void Render::choose_tower(sf::Event event)
{
    sf::Vector2f mousePos = game_window->mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
    auto setupSelectedTower = [&](const sf::Texture &texture, TowerType type)
    {
        selected_tower_sprite.setTexture(texture);
        float scale = game_board->get_block_size() / texture.getSize().x / 1.2f;
        selected_tower_sprite.setScale(scale, scale);
        selected_tower_sprite.setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
        selected_tower_type = type;
        isDragging = true;
    };

    if (NormalButton.contains(mousePos) && player_->get_money() >= 250)
    {
        setupSelectedTower(normalTowerTexture, TowerType::NORMAL);
    }
    else if (IceButton.contains(mousePos) && player_->get_money() >= 350)
    {
        setupSelectedTower(iceTowerTexture, TowerType::ICE);
    }
    else if (BombButton.contains(mousePos) && player_->get_money() >= 800)
    {
        setupSelectedTower(bombTowerTexture, TowerType::BOMB);
    }
}


