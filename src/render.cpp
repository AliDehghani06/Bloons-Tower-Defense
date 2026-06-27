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

void Render::handle_dragging(sf::Event event)
{
    sf::Vector2f mousePos = game_window->mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
    if (game_board->is_position_valid(mousePos))
    {
        sf::Vector2f snapped = game_board->snap_to_grid(mousePos);

        bool exists = std::any_of(player_->get_normal_towers().begin(), player_->get_normal_towers().end(),
                                  [&](const std::shared_ptr<Tower> &t)
                                  {
                                      return t->get_position() == snapped;
                                  });

        bool exists2 = std::any_of(player_->get_iced_towers().begin(), player_->get_iced_towers().end(),
                                   [&](const std::shared_ptr<Tower> &t)
                                   {
                                       return t->get_position() == snapped;
                                   });

        bool exists3 = std::any_of(player_->get_bomb_towers().begin(), player_->get_bomb_towers().end(),
                                   [&](const std::shared_ptr<Tower> &t)
                                   {
                                       return t->get_position() == snapped;
                                   });
        if (!exists && !exists2 && !exists3)
        {
            const sf::Texture *tex = nullptr;

            if (selected_tower_type == TowerType::NORMAL)
            {
                std::shared_ptr<Normal_tower> new_tower;
                tex = &normalTowerTexture;
                new_tower = std::make_shared<Normal_tower>(
                    snapped,
                    game_board->get_block_size(),
                    tex,
                    player_->get_balloons());
                if (new_tower != nullptr)
                    player_->add_Normal_tower(new_tower);
            }
            else if (selected_tower_type == TowerType::ICE)
            {
                std::shared_ptr<Iced_tower> new_tower;
                tex = &iceTowerTexture;
                new_tower = std::make_shared<Iced_tower>(
                    snapped,
                    game_board->get_block_size(),
                    tex,
                    player_->get_balloons());
                if (new_tower != nullptr)
                    player_->add_iced_tower(new_tower);
            }
            else if (selected_tower_type == TowerType::BOMB)
            {
                std::shared_ptr<Bomb_tower> new_tower;
                tex = &bombTowerTexture;
                new_tower = std::make_shared<Bomb_tower>(
                    snapped,
                    game_board->get_block_size(),
                    tex,
                    player_->get_balloons(),
                    100.0f);
                if (new_tower != nullptr)
                    player_->add_bomb_tower(new_tower);
            }
            player_->set_money(selected_tower_type);
            top_bar_details();
        }
    }
}

void Render::balloons_move(sf::Clock &gameClock)
{
    vector<shared_ptr<Balloon>> balloons = player_->get_balloons();
    float delta_time = gameClock.restart().asSeconds();
    for (auto it = balloons.begin(); it != balloons.end();)
    {
        auto &balloon = *it;
        balloon->move(delta_time);
        if (((int)(balloon->get_position_x() / game_board->get_block_size()) == (balloon->find_end_pos(game_map)).first) &&
            (int)(balloon->get_position_y() / game_board->get_block_size()) == ((balloon->find_end_pos(game_map)).second) + 1)
        {
            auto end = balloon->find_end_pos(game_map);
            player_->delete_balloon(balloon, "gone out");
            continue;
        }

        if (balloon->get_health() <= 0)
        {
            if (auto preg = std::dynamic_pointer_cast<PregnantBalloon>(balloon))
            {
                auto children = preg->release();
                balloons.insert(balloons.end(), children.begin(), children.end());
            }
            it = balloons.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void Render::handle_mouse()
{
    sf::Cursor arrowCursor;
    sf::Cursor handCursor;
    arrowCursor.loadFromSystem(sf::Cursor::Arrow);
    handCursor.loadFromSystem(sf::Cursor::Hand);
    sf::Vector2f mousePos = game_window->mapPixelToCoords(sf::Mouse::getPosition(*game_window));
    if (NormalButton.contains(mousePos) || IceButton.contains(mousePos) || BombButton.contains(mousePos) ||
        (isDragging && game_board->is_position_valid(mousePos)))
    {
        game_window->setMouseCursor(handCursor);
    }
    else
    {
        game_window->setMouseCursor(arrowCursor);
    }

    if (isDragging)
        selected_tower_sprite.setPosition(mousePos);
}

void Render::draw_all_items()
{
    game_window->clear(sf::Color(173, 216, 230));

    for (const auto &block : game_board->get_blocks())
        game_window->draw(block);

    for (const auto &tower : player_->get_normal_towers())
        tower->draw(*game_window);

    for (const auto &tower : player_->get_iced_towers())
        tower->draw(*game_window);

    for (const auto &tower : player_->get_bomb_towers())
        tower->draw(*game_window);

    if (selectedTower)
    {
        sf::CircleShape rangeCircle;
        float range = 120.0f;
        rangeCircle.setRadius(range);
        rangeCircle.setOrigin(range, range);
        rangeCircle.setPosition(selectedTower->get_position());
        rangeCircle.setFillColor(sf::Color(100, 100, 255, 100));
        game_window->draw(rangeCircle);
    }

    game_window->draw(rightPanel);
    game_window->draw(topBar);
    game_window->draw(topText);
    NormalButton.draw(*game_window, player_->get_money() >= 250);
    IceButton.draw(*game_window, player_->get_money() >= 350);
    BombButton.draw(*game_window, player_->get_money() >= 800);

    if (isDragging)
        game_window->draw(selected_tower_sprite);

    for (auto &balloon : player_->get_balloons())
        if (balloon->get_health() != 0)
            balloon->draw(*game_window);

    game_window->display();
}

void Render::tower_action()
{
    for (auto &tower : player_->get_normal_towers())
    {
        player_->delete_balloon(tower->action());
    }
    for (auto &tower : player_->get_iced_towers())
    {
        tower->action();
    }
    for (auto &tower : player_->get_bomb_towers())
    {
        player_->delete_balloons(tower->action());
    }
}

void Render::check_lose()
{
    if (player_->get_health() <= 0)
    {
        sf::Texture backgroundTexture;
        if (!backgroundTexture.loadFromFile("assets/sprites/lose_screen.jpeg"))
        {
            std::cerr << "Failed to load menu background image!" << std::endl;
        }

        sf::Sprite lose_screen;
        lose_screen.setTexture(backgroundTexture);
        lose_screen.setScale(
            (float)game_window->getSize().x / backgroundTexture.getSize().x,
            (float)game_window->getSize().y / backgroundTexture.getSize().y);
        while (game_window->isOpen())
        {
            sf::Event event;
            while (game_window->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    game_window->close();
                else if (event.type == sf::Event::KeyPressed &&
                         event.key.code == sf::Keyboard::Escape)
                    game_window->close();
            }

            game_window->clear();
            game_window->draw(lose_screen);
            game_window->display();
        }
    }
}

void Render::check_win()
{
    if (player_->get_round() > 3)
    {
        sf::Texture backgroundTexture;
        if (!backgroundTexture.loadFromFile("assets/sprites/win_screen.png"))
        {
            std::cerr << "Failed to load win_screen image!" << std::endl;
        }

        sf::Sprite lose_screen;
        lose_screen.setTexture(backgroundTexture);
        lose_screen.setScale(
            (float)game_window->getSize().x / backgroundTexture.getSize().x,
            (float)game_window->getSize().y / backgroundTexture.getSize().y);
        while (game_window->isOpen())
        {
            sf::Event event;
            while (game_window->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    game_window->close();
                else if (event.type == sf::Event::KeyPressed &&
                         event.key.code == sf::Keyboard::Escape)
                    game_window->close();
            }

            game_window->clear();
            game_window->draw(lose_screen);
            game_window->display();
        }
    }
}


