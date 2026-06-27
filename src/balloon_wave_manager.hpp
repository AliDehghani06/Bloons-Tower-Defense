#ifndef BALLOON_WAVE_MANAGER_HPP
#define BALLOON_WAVE_MANAGER_HPP

#include <functional>
#include <memory>
#include <random>
#include <chrono>
#include <thread>
#include <iostream>
#include "shared_balloon_queue.hpp"
#include "wave_configs.hpp"
#include "ballon.hpp"
#include "player.hpp"

using namespace std;

class BalloonWaveManager {
public:
    BalloonWaveManager(const std::vector<std::vector<char>> &game_map, Direction dir , float block_size);
    void setBalloonQueue(std::shared_ptr<SharedBalloonQueue> q);
    void startAttack(Player &player);

private:
    std::shared_ptr<SharedBalloonQueue> balloonQueue_;
    std::function<void(const std::string&)> launchBalloonCallback;
    std::random_device rd;
    std::mt19937 gen;
    const std::vector<std::vector<char>> &game_map_;
    Direction dir_;
    float blocks_size;
    void processWave(const ::AttackWave& wave,  Player &player);
    int getRandomGap(int min, int max);
};


#endif