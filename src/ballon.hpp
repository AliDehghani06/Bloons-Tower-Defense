#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "game_map.hpp"

class Normal_tower;
class Iced_tower;
class Bombed_tower;

enum class Direction
{
    Up,
    Down,
    Left,
    Right,
    Unknown
};

class Balloon
{
public:
    Balloon(Direction dir, const std::vector<std::vector<char>> *game_map,
            const std::string &texture_path, float block_size);
    virtual ~Balloon() = default;
    virtual void take_damage() = 0;
    virtual void move(float time) = 0;
    virtual void draw(sf::RenderWindow &window);
    virtual void pause(float time)
    {
        freeze_time_remaining = time;
        frozen = true;
    }
    virtual std::vector<std::shared_ptr<Balloon>> release();

    void freeze();
    void update_freeze(float time);
    bool is_frozen() const;

    int get_health() const;
    static std::pair<int, int> find_start_pos(const std::vector<std::vector<char>> &map);
    static std::pair<int, int> find_end_pos(const std::vector<std::vector<char>> &map);
    float get_position_x() const;
    float get_position_y() const;
    sf::Vector2f get_position() const;
    sf::Vector2f get_speed() const;
    virtual std::string type() = 0;
    void update_sprite_rotation();
    static Direction make_balloon_decision(Direction current_dir,
                                           sf::Vector2f position,
                                           float velocity,
                                           const std::vector<std::vector<char>> &playground, float block_size);

    ;

protected:
    int health;
    float block_size;
    float position_x;
    float position_y;
    sf::Vector2f speed;
    float size_of_speed;
    Direction direction;
    const std::vector<std::vector<char>> *map;
    sf::Texture texture;
    std::shared_ptr<sf::Sprite> sprite;
    bool frozen = false;
    float freeze_time_remaining = 0.0f;
    const float FREEZE_DURATION = 0.5f;

    void update_speed();
};

class NormalBalloon : public Balloon
{
public:
    NormalBalloon(Direction dir, const std::vector<std::vector<char>> *game_map , float block_size);
    NormalBalloon(float x, float y, Direction dir, const std::vector<std::vector<char>> *game_map , float block_size);
    Direction get_opposite_direction(Direction dir);
    void take_damage() override;
    void move(float time) override;
    void update_sprite_rotation();
    void pause(float time) override
    {
        Balloon::pause(time);
    }
    std::string type() override
    {
        return "Normal";
    }
};

class PregnantBalloon : public Balloon
{
public:
    PregnantBalloon(Direction dir, const std::vector<std::vector<char>> *game_map , float block_size);
    std::vector<std::shared_ptr<Balloon>> release() override;
    void update_sprite_rotation();
    void take_damage() override;
    void move(float time) override;
    void pause(float time) override
    {
        Balloon::pause(time);
    }
    std::string type() override
    {
        return "Pregnant";
    }
};