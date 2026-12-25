#ifndef BATTLERUN_H
#define BATTLERUN_H

#include "Enemy.h"
#include "KeyChord.h"
#include "RunConfig.h"
#include <ostream>
#include <random>
#include <string>
#include <vector>
#include <memory>
#include "BuffStrategy.h"
#include "Catalog.h"


class BattleRun{
    private:
        RunConfig config;
        Catalog<KeyChord> chordCatalog;
        Catalog<BuffOffer> buffCatalog;
        double knockbackMultiplier;
        double slowMultiplier;
        std::vector<std::unique_ptr<Enemy>> activeEnemies;
        int baseHp;
        int score;
        int combo;
        int gold;
        std::mt19937 rng;
        std::vector<KeyChord> generateRandomSequence(int minSteps, int maxSteps, int maxDifficulty);

        public:
            explicit BattleRun(const RunConfig& config_);
            bool loadAndSpawnWave(const std::string& chordsPath, const std::string& enemiesPath, int enemyCount);
            int processInput(const KeyChord& input);
            void advanceTime(double deltaSeconds);
            bool isGameOver() const;
            bool isVictory() const;
            friend std::ostream& operator<<(std::ostream& os, const BattleRun& run);
            BattleRun(const BattleRun& other);
            BattleRun& operator=(BattleRun other);
            ~BattleRun() = default;
            friend void swap(BattleRun& first, BattleRun& second) noexcept;
            void loadBuffs(const std::string& buffsPath);
            std::string buyBuff(const std::string& buffId);
};


#endif