#include "player.hpp"

Player::Player(int health, int money, int round)
    : health_(health), money_(money), round_(round)
{
    if (!balloonPopBuffer.loadFromFile("assets/sounds/28_Pop4.wav"))
    {
        std::cerr << "Failed to load pop.wav\n";
    }
    balloonPopSound.setBuffer(balloonPopBuffer);
    balloonPopSound.setVolume(100);
}

void Player::set_health(int gone_bloons)
{
    health_ -= gone_bloons;
}

void Player::set_money(TowerType type)
{
    if (type == TowerType::NORMAL)
        money_ -= 250;
    else if (type == TowerType::ICE)
        money_ -= 350;
    else
        money_ -= 800;
}

void Player::set_round()
{
    round_++;
}

void Player::add_Normal_tower(std::shared_ptr<Normal_tower> Normal_tower)
{
    Normal_towers.push_back(move(Normal_tower));
}

void Player::add_iced_tower(std::shared_ptr<Iced_tower> iced_tower)
{
    iced_towers.push_back(move(iced_tower));
}

void Player::add_bomb_tower(std::shared_ptr<Bomb_tower> Bomb_tower)
{
    Bomb_towers.push_back(move(Bomb_tower));
}

void Player::add_balloon(std::shared_ptr<Balloon> balloon)
{
    balloons.push_back(std::move(balloon));
}

void Player::delete_balloon(std::shared_ptr<Balloon> balloon, const std::string use)
{
    auto it = std::find(balloons.begin(), balloons.end(), balloon);
    if (it != balloons.end() && use == "gone out")
    {
        balloons.erase(it);
        health_--;
    }
    else if (it != balloons.end())
    {
        balloonPopSound.play();
        balloons.erase(it);
        money_ += 50;
        if (balloon->type() == "Pregnant")
        {
            std::vector<std::shared_ptr<Balloon>> balloons = balloon->release();
            add_balloon(balloons[0]);
            add_balloon(balloons[1]);
        }
    }
}

void Player::delete_balloons(std::vector<std::shared_ptr<Balloon>> balloon)
{

    for (auto &target : balloon)
    {
        auto it = std::find(balloons.begin(), balloons.end(), target);
        if (it != balloons.end())
        {
            balloons.erase(it);
            money_ += 50;
            if (target->type() == "Pregnant")
            {
                std::vector<std::shared_ptr<Balloon>> balloons = target->release();
                balloon[0]->update_sprite_rotation();
                balloon[1]->update_sprite_rotation();
                add_balloon(balloons[0]);
                add_balloon(balloons[1]);
            }
        }
    }
}
