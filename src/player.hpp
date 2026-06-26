#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SFML/Audio.hpp>
#include "tower.hpp"
#include "ballon.hpp"
#include <memory>
#include <vector>

class Player
{
public:
    Player(int health, int money, int round);

    void set_health(int gone_bloons);
    void set_money(TowerType type);
    void set_money();
    void set_round();

    void add_balloon(std::shared_ptr<Balloon> balloon);
    void add_Normal_tower(std::shared_ptr<Normal_tower> Normal_tower);
    void add_iced_tower(std::shared_ptr<Iced_tower> Iced_tower);
    void add_bomb_tower(std::shared_ptr<Bomb_tower> Bomb_tower);

    const std::vector<std::shared_ptr<Balloon>> &get_balloons() const { return balloons; };
    const std::vector<std::shared_ptr<Normal_tower>> &get_normal_towers() const { return Normal_towers; };
    const std::vector<std::shared_ptr<Iced_tower>> &get_iced_towers() const { return iced_towers; };
    const std::vector<std::shared_ptr<Bomb_tower>> &get_bomb_towers() const { return Bomb_towers; };

    int get_health() const { return health_; }
    int get_money() const { return money_; }
    int get_round() const { return round_; }

    // void add_released_balloons(std::vector<std::shared_ptr<NormalBalloon>> balloon);
    void delete_balloon(std::shared_ptr<Balloon> balloon, const std::string use = " ");
    void delete_balloons(std::vector<std::shared_ptr<Balloon>> balloon);

private:
    int health_;
    int money_;
    int round_;
    std::vector<std::shared_ptr<Normal_tower>> Normal_towers;
    std::vector<std::shared_ptr<Iced_tower>> iced_towers;
    std::vector<std::shared_ptr<Bomb_tower>> Bomb_towers;
    std::vector<std::shared_ptr<Balloon>> balloons;
    sf::SoundBuffer balloonPopBuffer;
    sf::Sound balloonPopSound;
};
#endif