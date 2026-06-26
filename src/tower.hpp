#pragma once
#include <vector>
#include <chrono>
#include <memory>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

class Balloon;

enum class TowerType
{
    NORMAL,
    ICE,
    BOMB
};

class Tower
{
protected:
    TowerType type_;
    const sf::Texture* texture_;
    sf::Sprite sprite_;
    sf::Vector2f position_;
    const float domain_ = 2000.0f;
    float second_to_next_shot_;
    std::vector<std::shared_ptr<Balloon>> balloons_;
    std::chrono::steady_clock::time_point last_shot_time_;

public:
    Tower(TowerType type, sf::Vector2f pos, float size, const sf::Texture* texture,
          std::vector<std::shared_ptr<Balloon>> balloons);
    virtual ~Tower() = default;

    virtual void draw(sf::RenderWindow& window) const;
    sf::Vector2f get_position() const;
    std::vector<std::shared_ptr<Balloon>> find_ballons_in_domain();
    float calc_distance_from_ballon(const Balloon& balloon);
    std::shared_ptr<Balloon> find_the_closest_ballon();
    void pause();
    bool can_shoot();
    float get_second_to_next_shot() const { return second_to_next_shot_; }
    void set_balloons(std::vector<std::shared_ptr<Balloon>> balloon);
};

class Normal_tower : public Tower
{
public:
    Normal_tower(sf::Vector2f pos, float size, const sf::Texture* texture, std::vector<std::shared_ptr<Balloon>> balloons);
    std::shared_ptr<Balloon>  action();
};

class Iced_tower : public Tower
{
public:
    Iced_tower(sf::Vector2f pos, float size, const sf::Texture* texture, std::vector<std::shared_ptr<Balloon>> balloons);
    void  action();
    std::vector<std::shared_ptr<Balloon>> find_unfreezed_ballons_in_domain();
};

class Bomb_tower : public Tower
{
public:
    Bomb_tower(sf::Vector2f pos, float size, const sf::Texture* texture, std::vector<std::shared_ptr<Balloon>> balloons,
               float blast_radius);
    std::vector<std::shared_ptr<Balloon>> action();

private:
    float blast_radius_;
    sf::SoundBuffer bombShotBuffer;
    sf::Sound bombShotSound;
};