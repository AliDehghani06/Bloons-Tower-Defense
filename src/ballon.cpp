#include "ballon.hpp"
#include <cmath>

const float TOP_MARGIN = 72.0f; 

float directionToAngle(Direction dir)
{
    switch (dir)
    {
    case Direction::Up:
        return 270.0f;
    case Direction::Down:
        return 90.0f;
    case Direction::Left:
        return 180.0f;
    case Direction::Right:
        return 0.0f;
    default:
        return 0.0f;
    }
}

// ==================== Balloon ====================

Direction Balloon::make_balloon_decision(Direction current_dir,
                                        sf::Vector2f position,
                                        float velocity,
                                        const std::vector<std::vector<char>>& playground, float size)
{
    float cp_x = position.x;
    float cp_y = position.y - TOP_MARGIN;


    while (cp_x > size)
    {
        cp_x -= size;
    }
    while (cp_y > size)
    {
        cp_y -= size;
    }
    
    if (std::abs(cp_x - size / 2) > velocity ||
        std::abs(cp_y - size / 2) > velocity)
    {
        return current_dir;
    }

    int pos_x = static_cast<int>(position.x / size);
    int pos_y = static_cast<int>((position.y - TOP_MARGIN) / size); // Adjust for top margin

    switch (current_dir)
    {
    case Direction::Right:
        if (pos_x + 1 < (int)playground[0].size() &&
            (playground[pos_y][pos_x + 1] == 'O' || playground[pos_y][pos_x + 1] == 'F'))
        {
            return Direction::Right;
        }
        if (pos_y + 1 < (int)playground.size() &&
            (playground[pos_y + 1][pos_x] == 'O' || playground[pos_y + 1][pos_x] == 'F'))
        {
            return Direction::Down;
        }
        if (pos_y > 0 &&
            (playground[pos_y - 1][pos_x] == 'O' || playground[pos_y - 1][pos_x] == 'F'))
        {
            return Direction::Up;
        }
        break;
    case Direction::Left:
        if (pos_x > 0 &&
            (playground[pos_y][pos_x - 1] == 'O' || playground[pos_y][pos_x - 1] == 'F'))
        {
            return Direction::Left;
        }
        if (pos_y + 1 < (int)playground.size() &&
            (playground[pos_y + 1][pos_x] == 'O' || playground[pos_y + 1][pos_x] == 'F'))
        {
            return Direction::Down;
        }
        if (pos_y > 0 &&
            (playground[pos_y - 1][pos_x] == 'O' || playground[pos_y - 1][pos_x] == 'F'))
        {
            return Direction::Up;
        }
        break;
    case Direction::Down:
        if (pos_y + 1 < (int)playground.size() &&
            (playground[pos_y + 1][pos_x] == 'O' || playground[pos_y + 1][pos_x] == 'F'))
        {
            return Direction::Down;
        }
        if (pos_x + 1 < (int)playground[0].size() &&
            (playground[pos_y][pos_x + 1] == 'O' || playground[pos_y][pos_x + 1] == 'F'))
        {
            return Direction::Right;
        }
        if (pos_x > 0 &&
            (playground[pos_y][pos_x - 1] == 'O' || playground[pos_y][pos_x - 1] == 'F'))
        {
            return Direction::Left;
        }
        break;
    case Direction::Up:
        if (pos_y > 0 &&
            (playground[pos_y - 1][pos_x] == 'O' || playground[pos_y - 1][pos_x] == 'F'))
        {
            return Direction::Up;
        }
        if (pos_x + 1 < (int)playground[0].size() &&
            (playground[pos_y][pos_x + 1] == 'O' || playground[pos_y][pos_x + 1] == 'F'))
        {
            return Direction::Right;
        }
        if (pos_x > 0 &&
            (playground[pos_y][pos_x - 1] == 'O' || playground[pos_y][pos_x - 1] == 'F'))
        {
            return Direction::Left;
        }
        break;
    default:
        return Direction::Unknown;
    }
    return Direction::Unknown;
}

Balloon::Balloon(Direction dir, const std::vector<std::vector<char>>* game_map,
                const std::string& texture_path , float blocksize)
    : direction(dir), map(game_map), size_of_speed(100.0f), frozen(false), freeze_time_remaining(0.0f) , block_size(blocksize)
{
    auto start_pos = find_start_pos(*map);
    position_x = static_cast<float>(start_pos.first) * block_size + block_size / 2;
    position_y = static_cast<float>(start_pos.second) * block_size + block_size / 2 + TOP_MARGIN;

    if (!texture.loadFromFile(texture_path))
    {
        // Handle error
    }

    sprite = std::make_shared<sf::Sprite>(texture);
    sprite->setScale(sf::Vector2f(0.33f, 0.33f));
    sprite->setOrigin(texture.getSize().x / 2.0f, texture.getSize().y / 2.0f);
    update_speed();
}
void Balloon::draw(sf::RenderWindow& window)
{
    sprite->setPosition(position_x, position_y);
    window.draw(*sprite);
}

void Balloon::freeze()
{
    frozen = true;
    freeze_time_remaining = FREEZE_DURATION;
}

void Balloon::update_freeze(float time)
{
    if (frozen)
    {
        freeze_time_remaining -= time;
        if (freeze_time_remaining <= 0.0f)
        {
            frozen = false;
            freeze_time_remaining = 0.0f;
        }
    }
}

bool Balloon::is_frozen() const
{
    return frozen;
}

int Balloon::get_health() const
{
    return health;
}

float Balloon::get_position_x() const
{
    return position_x;
}

float Balloon::get_position_y() const
{
    return position_y;
}

sf::Vector2f Balloon::get_position() const{
    sf::Vector2f pos;
    pos.x = position_x;
    pos.y = position_y;
    return pos;
}

sf::Vector2f Balloon::get_speed() const
{
    return speed;
}

void Balloon::update_speed()
{
    switch (direction)
    {
    case Direction::Up:
        speed = sf::Vector2f(0.0f, -size_of_speed);
        break;
    case Direction::Down:
        speed = sf::Vector2f(0.0f, size_of_speed);
        break;
    case Direction::Left:
        speed = sf::Vector2f(-size_of_speed, 0.0f);
        break;
    case Direction::Right:
        speed = sf::Vector2f(size_of_speed, 0.0f);
        break;
    default:
        speed = sf::Vector2f(0.0f, 0.0f);
    }
}

std::pair<int, int> Balloon::find_start_pos(const std::vector<std::vector<char>>& map)
{
    for (size_t y = 0; y < map.size(); ++y)
    {
        for (size_t x = 0; x < map[y].size(); ++x)
        {
            if (map[y][x] == 'S')
            {
                return {x, y};
            }
        }
    }
    return {0, 0};
}

std::pair<int, int> Balloon::find_end_pos(const std::vector<std::vector<char>>& map)
{
    for (size_t y = 0; y < map.size(); ++y)
    {
        for (size_t x = 0; x < map[y].size(); ++x)
        {
            if (map[y][x] == 'F')
            {
                return {x, y};
            }
        }
    }
    return {0, 0};
}

// ==================== NormalBalloon ====================

NormalBalloon::NormalBalloon(Direction dir, const std::vector<std::vector<char>>* game_map , float blocksize)
    : Balloon(dir, game_map, "assets/sprites/normal.png" , blocksize)
{
    health = 1;

}

NormalBalloon::NormalBalloon(float x, float y, Direction dir, const std::vector<std::vector<char>>* game_map , float blocksize)
    : Balloon(dir, game_map, "assets/sprites/normal.png" , blocksize)
{
    position_x = x;
    position_y = y;
    health = 1;

}

void NormalBalloon::take_damage()
{
    if (health > 0)
    {
        health--;
    }
}

void NormalBalloon::move(float time)
{
    if (frozen)
    {
        update_freeze(time);
        return;
    }

    float new_x = position_x + speed.x * time;
    float new_y = position_y + speed.y * time;

    Direction new_direction = make_balloon_decision(direction,
                                                  sf::Vector2f(new_x, new_y),
                                                  size_of_speed * time,
                                                  *map, block_size);

    if (new_direction != direction && new_direction != Direction::Unknown)
    {
        direction = new_direction;
        update_speed();
        update_sprite_rotation();
    }

    position_x = new_x;
    position_y = new_y;
}

Direction NormalBalloon::get_opposite_direction(Direction dir)
{
    switch (dir)
    {
    case Direction::Up:
        return Direction::Down;
    case Direction::Down:
        return Direction::Up;
    case Direction::Left:
        return Direction::Right;
    case Direction::Right:
        return Direction::Left;
    default:
        return Direction::Unknown;
    }
}

void NormalBalloon::update_sprite_rotation()
{
    if (sprite)
    {
        sprite->setRotation(directionToAngle(direction));
    }
}


void Balloon::update_sprite_rotation()
{
    if (sprite)
    {
        sprite->setRotation(directionToAngle(direction));
    }
}





// ==================== PregnantBalloon ====================

PregnantBalloon::PregnantBalloon(Direction dir, const std::vector<std::vector<char>>* game_map , float blocksize)
    : Balloon(dir, game_map, "assets/sprites/bardar.png" , blocksize)
{
    health = 1;

}

std::vector<std::shared_ptr<Balloon>> Balloon::release()
{
    std::vector<std::shared_ptr<Balloon>> balloons;
    balloons.push_back(std::make_shared<NormalBalloon>(position_x, position_y, direction, map , block_size));
    balloons.push_back(std::make_shared<NormalBalloon>(position_x, position_y, direction, map , block_size));
    return balloons;
}

std::vector<std::shared_ptr<Balloon>> PregnantBalloon::release()
{
    std::vector<std::shared_ptr<Balloon>> balloons;
    if(direction == Direction::Up || direction == Direction::Down)
        balloons.push_back(std::make_shared<NormalBalloon>(position_x , position_y + 10, direction, map , block_size));
    else if(direction == Direction::Left || direction == Direction::Right)
        balloons.push_back(std::make_shared<NormalBalloon>(position_x + 10 , position_y, direction, map , block_size));
    balloons.push_back(std::make_shared<NormalBalloon>(position_x, position_y, direction, map , block_size));
    return balloons;
}


void PregnantBalloon::take_damage()
{

    if (health > 0)
    {
        health--;
        release();
    }
}

void PregnantBalloon::move(float time)
{
    if (frozen)
    {
        update_freeze(time);
        return;
    }

    float new_x = position_x + speed.x * time;
    float new_y = position_y + speed.y * time;

    Direction new_direction = make_balloon_decision(direction,
                                                  sf::Vector2f(new_x, new_y),
                                                  size_of_speed * time,
                                                  *map, block_size);

    if (new_direction != direction && new_direction != Direction::Unknown)
    {
        direction = new_direction;
        update_speed();
        update_sprite_rotation();
    }

    position_x = new_x;
    position_y = new_y;
}

void PregnantBalloon::update_sprite_rotation()
{
    if (sprite)
    {
        sprite->setRotation(directionToAngle(direction));
    }
}