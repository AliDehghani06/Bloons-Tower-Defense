#include "tower.hpp"
#include "ballon.hpp"
#include <vector>
#include <cmath>
#include <chrono>
#include <iostream>

Tower::Tower(TowerType type, sf::Vector2f pos, float size, const sf::Texture *texture,
             std::vector<std::shared_ptr<Balloon>> balloons)
    : type_(type), texture_(texture), position_(pos), balloons_(balloons),
      last_shot_time_(std::chrono::steady_clock::now()),
      domain_(200.0f),
      second_to_next_shot_(3.0f)
{
    sprite_.setTexture(*texture_);
    float scale = size / texture_->getSize().x / 1.2f;
    sprite_.setScale(scale, scale);
    sprite_.setOrigin(texture_->getSize().x / 2, texture_->getSize().y / 2);
    sprite_.setPosition(pos);
}

void Tower::set_balloons(std::vector<std::shared_ptr<Balloon>> balloon)
{
    balloons_ = balloon;
}

void Tower::draw(sf::RenderWindow &window) const
{
    window.draw(sprite_);
}

sf::Vector2f Tower::get_position() const
{
    return sprite_.getPosition();
}

std::vector<std::shared_ptr<Balloon>> Tower::find_ballons_in_domain()
{
    std::vector<std::shared_ptr<Balloon>> balloons_in_domain;
    for (auto &balloon : balloons_)
    {
        float distance = calc_distance_from_ballon(*balloon);
        if (distance <= domain_)
        {
            balloons_in_domain.emplace_back(balloon);
        }
    }
    return balloons_in_domain;
}

float Tower::calc_distance_from_ballon(const Balloon &balloon)
{
    float dx = position_.x - balloon.get_position_x();
    float dy = position_.y - balloon.get_position_y();
    float distance = std::sqrt(dx * dx + dy * dy);
    return distance;
}

std::shared_ptr<Balloon> Tower::find_the_closest_ballon()
{
    auto in_domain = find_ballons_in_domain();
    if (in_domain.empty())
    {
        return nullptr;
    }

    auto closest = in_domain.front();
    float min_distance = calc_distance_from_ballon(*closest);

    for (auto &balloon : in_domain)
    {
        float temp_distance = calc_distance_from_ballon(*balloon);
        if (temp_distance < min_distance)
        {
            min_distance = temp_distance;
            closest = balloon;
        }
    }
    return closest;
}

bool Tower::can_shoot()
{
    using namespace std::chrono;
    auto now = steady_clock::now();
    duration<float> elapsed = now - last_shot_time_;
    bool can = elapsed.count() >= second_to_next_shot_;
    return can;
}

void Tower::pause()
{
    last_shot_time_ = std::chrono::steady_clock::now();
}

Normal_tower::Normal_tower(sf::Vector2f pos, float size, const sf::Texture *texture,
                           std::vector<std::shared_ptr<Balloon>> balloons)
    : Tower(TowerType::NORMAL, pos, size, texture, balloons) {}

std::shared_ptr<Balloon> Normal_tower::action()
{
    if (!can_shoot())
    {
        return nullptr;
    }
    auto balloon = find_the_closest_ballon();
    if (balloon)
    {
        balloon->take_damage();
        pause();
    }
    return balloon;
}

Iced_tower::Iced_tower(sf::Vector2f pos, float size, const sf::Texture *texture,
                       std::vector<std::shared_ptr<Balloon>> balloons)
    : Tower(TowerType::ICE, pos, size, texture, balloons) {}

void Iced_tower::action()
{
    if (!can_shoot())
    {
        return;
    }
    auto balloon = find_the_closest_ballon();
    if (balloon)
    {
        balloon->freeze();
        pause();
    }
}

std::vector<std::shared_ptr<Balloon>> Iced_tower::find_unfreezed_ballons_in_domain()
{
    std::vector<std::shared_ptr<Balloon>> unfreezed;
    for (auto &balloon : find_ballons_in_domain())
    {
        if (!balloon->is_frozen())
        {
            unfreezed.emplace_back(balloon);
        }
    }
    return unfreezed;
}

Bomb_tower::Bomb_tower(sf::Vector2f pos, float size, const sf::Texture *texture,
                       std::vector<std::shared_ptr<Balloon>> balloons, float blast_radius)
    : Tower(TowerType::BOMB, pos, size, texture, balloons), blast_radius_(blast_radius)
{
    if (!bombShotBuffer.loadFromFile("assets/sounds/bomb_shot.mp3"))
    {
        std::cerr << "Failed to load pop.wav\n";
    }
    bombShotSound.setBuffer(bombShotBuffer);
    bombShotSound.setVolume(100);
}

bool is_valid_balloon(const std::shared_ptr<Balloon> &balloon)
{
    if (!balloon)
    {
        std::cerr << "Error: Null balloon pointer!" << std::endl;
        return false;
    }
    try
    {
        balloon->get_health();
        balloon->get_position();
        return true;
    }
    catch (...)
    {
        std::cerr << "Error: Invalid balloon object!" << std::endl;
        return false;
    }
}

std::vector<std::shared_ptr<Balloon>> Bomb_tower::action()
{
    std::vector<std::shared_ptr<Balloon>> empty;

    if (!can_shoot())
    {
        return empty;
    }

    auto in_domain = find_ballons_in_domain();
    if (in_domain.empty())
    {
        return empty;
    }

    int best_count = 0;
    std::shared_ptr<Balloon> best_target = nullptr;
    std::vector<std::shared_ptr<Balloon>> affected_balloons;
    int index = 0;
    int target_index = 0;


    for (auto &target : in_domain)
    {

        std::vector<std::shared_ptr<Balloon>> temp_affected;
        auto target_pos = target->get_position();

        for (auto &other : in_domain)
        {
            if (other->is_frozen())
                continue; // Skip frozen balloons

            auto other_pos = other->get_position();
            float dx = target_pos.x - other_pos.x;
            float dy = target_pos.y - other_pos.y;
            float dist = std::sqrt(dx * dx + dy * dy);

            if (dist <= blast_radius_)
            {
                temp_affected.push_back(other);
            }
        }

        int count = temp_affected.size();
        if (count > best_count)
        {
            best_count = count;
            best_target = target;
            affected_balloons = temp_affected;
            target_index = index;
        }
        ++index;
    }

    if (!best_target)
    {
        return empty;
    }

    auto center = best_target->get_position();

    for (auto &balloon : affected_balloons)
    {
        auto pos = balloon->get_position();
        balloon->take_damage();
    }
    bombShotSound.play();
    pause();
    return affected_balloons;
}