#include "balloon_wave_manager.hpp"
#include <chrono>
#include <thread>

BalloonWaveManager::BalloonWaveManager(const std::vector<std::vector<char>> &game_map, Direction dir , float blocksize)
    : game_map_(game_map), gen(rd()), dir_(dir) , blocks_size(blocksize) {}

void BalloonWaveManager::startAttack(Player &player)
{
    bool isFirstWave = true;
    for (const auto &wave : ATTACKING_PLAN)
    {
        if (!isFirstWave)
        {
            std::this_thread::sleep_for(std::chrono::seconds(WAVE_LAUNCH_GAP_SECS));
        }
        else
        {
            isFirstWave = false;
        }

        auto waveStartTime = std::chrono::steady_clock::now();

        processWave(wave, player);

        auto waveEndTime = std::chrono::steady_clock::now();
        auto waveDuration = std::chrono::duration_cast<std::chrono::seconds>(
                                waveEndTime - waveStartTime)
                                .count();

        if (waveDuration < WAVE_LAUNCH_GAP_SECS)
        {
            std::this_thread::sleep_for(
                std::chrono::seconds(WAVE_LAUNCH_GAP_SECS - waveDuration));
        }
        while (!player.get_balloons().empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        player.set_round();
    }
}

void BalloonWaveManager::processWave(const ::AttackWave &wave, Player &player)
{
    std::vector<std::string> shuffledTypes;

    for (const auto &enemy : wave.enemiesCount)
    {
        for (int i = 0; i < enemy.second; ++i)
        {
            shuffledTypes.push_back(enemy.first);
        }
    }

    std::shuffle(shuffledTypes.begin(), shuffledTypes.end(), gen);
    for (const auto &type : shuffledTypes)
    {
        std::shared_ptr<Balloon> balloon;

        if (type == "Normal")
        {
            balloon = std::make_shared<NormalBalloon>(dir_, &game_map_ , blocks_size);
        }
        else if (type == "Pregnant")
        {
            balloon = std::make_shared<PregnantBalloon>(dir_, &game_map_ , blocks_size);
        }
        else
        {
            std::cerr << "Unknown balloon type: " << type << std::endl;
            continue;
        }
        if (balloonQueue_)
        {
            balloonQueue_->push(balloon);
        }

        int gap = getRandomGap(wave.enemyLaunchGapMs.first, wave.enemyLaunchGapMs.second);
        std::this_thread::sleep_for(std::chrono::milliseconds(gap));
    }
}


int BalloonWaveManager::getRandomGap(int min, int max)
{
    std::uniform_int_distribution<> distr(min, max);
    return distr(gen);
}

void BalloonWaveManager::setBalloonQueue(std::shared_ptr<SharedBalloonQueue> q)
{
    balloonQueue_ = q;
}
