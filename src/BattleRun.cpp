#include "BattleRun.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include "GameExceptions.h"
#include "EnemyTypes.h"
#include <utility>
#include "EnemyFactory.h"

BattleRun::BattleRun(const RunConfig& config_): config(config_), chordCatalog(), buffCatalog(), knockbackMultiplier(1.0), slowMultiplier(1.0), activeEnemies(), baseHp(config_.getStartingBaseHp()), score(0), combo(0), gold(0), rng(config_.getSeed()){}

bool BattleRun::isGameOver() const {
    return baseHp <= 0;
}

bool BattleRun::isVictory() const {
    return (baseHp > 0 && activeEnemies.empty());
}

std::ostream& operator<<(std::ostream& os, const BattleRun& run) {
    os << run.config << " " << run.baseHp << " " << run.score << " " << run.combo << " " << run.gold << " \n";
    
    for(size_t i = 0; i < run.activeEnemies.size(); ++i)
        os << "  - " << *run.activeEnemies[i] << "\n";
    return os;
}

void BattleRun::advanceTime(double deltaSeconds){
    for (size_t i = 0; i < activeEnemies.size(); ){
        activeEnemies[i]->advance(deltaSeconds, config.getSpeedMultiplier() * slowMultiplier);
        if (activeEnemies[i]->reachedBase())
        {
            baseHp = baseHp - activeEnemies[i]->getDamage();
            if(baseHp < 0)
                baseHp = 0;
            activeEnemies.erase(activeEnemies.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
            ++i;
    }

}

int BattleRun::processInput(const KeyChord& input){
    int hits = 0;
    for (size_t i = 0; i < activeEnemies.size(); ){
        if (activeEnemies[i]->tryHit(input, 10.0 * knockbackMultiplier))
        {
            ++hits;
            ++combo;
            score = score + 10 * input.getDifficulty() * combo;
            if (const auto* boss = dynamic_cast<const BossCat*>(activeEnemies[i].get()); boss != nullptr && boss->isEnraged()) {
                 score += 25;
            }
            if (activeEnemies[i]->isDefeated())
            {
                gold += activeEnemies[i]->getReward();
                score += 50;
                activeEnemies.erase(activeEnemies.begin() + static_cast<std::ptrdiff_t>(i));
            }
            else
                ++i;
        }
        else
            ++i;
    }
    if(hits == 0)
        combo = 0;
    return hits;
}

std::vector<KeyChord> BattleRun::generateRandomSequence(int minSteps, int maxSteps, int maxDifficulty){
    Catalog<KeyChord> eligible;
    /*
    for (size_t i = 0; i < chordCatalog.size(); ++i)
        if(chordCatalog[i].getDifficulty() <= maxDifficulty)
            eligible.push_back(chordCatalog[i]); */ // Dam update la o versiune mai curata

    for (const auto& c : chordCatalog.getAll()) 
        if (c.getDifficulty() <= maxDifficulty) 
            eligible.add(c);
    
    if(eligible.empty())
        return {};
    if(maxSteps < minSteps)
        maxSteps = minSteps;
    std::uniform_int_distribution<int> lenDist(minSteps, maxSteps);
    int length = lenDist(rng);
    //std::uniform_int_distribution<size_t> idxDist(0, eligible.size() - 1); 
    //nu mai folosim prentru ca am inlocuit vectorul cu Catalog
    std::vector<KeyChord> result;
    for (int i = 0; i < length; ++i)
        result.push_back(eligible.pickRandom(rng));
        //result.push_back(eligible[idxDist(rng)]); schimbat pentru ca am inlocuit vectorul cu Catalog
    return result;
}



bool BattleRun::loadAndSpawnWave(const std::string& chordsPath, const std::string& enemiesPath, int enemyCount){
    EnemyFactory::registerDefaultTypes();
    if(enemyCount <= 0) throw InvalidConfigException("Enemy count must be positive");
    std::ifstream chordsFile(chordsPath);
    if(!chordsFile.is_open()) throw DataLoadException("Cannot open " + chordsPath);
        
    nlohmann::json chordsJson; 
    chordsFile >> chordsJson;
    chordCatalog.clear();
    for (const auto& item : chordsJson["chords"]){
        //int id = item["id"].get<int>();
        std::vector<std::string> keys = item["keys"].get<std::vector<std::string>>();
        int difficulty = item["difficulty"].get<int>();
        //chordCatalog.push_back(KeyChord(id, keys, difficulty));
        //chordCatalog.push_back(KeyChord(keys, difficulty)); a fost si nu va mai fi
        chordCatalog.add(KeyChord(keys, difficulty));
    }
    
    std::ifstream enemiesFile(enemiesPath);
    if (!enemiesFile.is_open()) throw DataLoadException("Cannot open " + enemiesPath);
    nlohmann::json enemiesJson;
    enemiesFile >> enemiesJson;
    const auto& enemyList = enemiesJson["enemies"];
    if (enemyList.empty() || chordCatalog.empty()) throw DataLoadException("JSON data cannot be empty");

    activeEnemies.clear();
    std::uniform_int_distribution<size_t> enemyDist(0, enemyList.size() - 1);
    for (int i = 0; i < enemyCount; ++i) {
        size_t idx = enemyDist(rng);
        if (i == enemyCount - 1 && config.getSelectedBoss() != "random")
            for (size_t j = 0; j < enemyList.size(); ++j)
                if(enemyList[j]["name"].get<std::string>() == config.getSelectedBoss())
                    {
                        idx = j;
                        break;
                    }
        const auto& e = enemyList[idx];
        std::string name = e["name"].get<std::string>();
        double speed = e["speed"].get<double>();
        int damage = e["damage"].get<int>();
        int reward = e["reward"].get<int>();
        bool revealOneByOne = e["revealOneByOne"].get<bool>();
        int minSteps = e["minSteps"].get<int>();
        int maxSteps = e["maxSteps"].get<int>();
        int maxChordDifficulty = e["maxChordDifficulty"].get<int>();
        std::string type = e["type"].get<std::string>();
        double specialParam = e["specialParam"].get<double>();
        int maxDiff = maxChordDifficulty;
        if (config.getMaxChordDifficulty() < maxDiff) 
            maxDiff = config.getMaxChordDifficulty();
        std::vector<KeyChord> seq = generateRandomSequence(minSteps + config.getExtraSteps(), maxSteps + config.getExtraSteps(), maxDiff);
        /*
        if (type == "runner")
            activeEnemies.push_back(std::make_unique<RunnerCat>(name, 100.0 + i * 25.0, speed, damage, reward, revealOneByOne, seq, specialParam));
        else if (type == "boss")
            activeEnemies.push_back(std::make_unique<BossCat>(name, 100.0 + i * 25.0, speed, damage, reward, revealOneByOne, seq, specialParam));
        else
            activeEnemies.push_back(std::make_unique<ArmoredCat>(name, 100.0 + i * 25.0, speed, damage, reward, revealOneByOne, seq, specialParam));
        */ //Dam update la o versiune mai curata
        EnemySpec spec{name, 100.0 + i * 25.0, speed, damage, reward, revealOneByOne, seq, specialParam};
        activeEnemies.push_back(EnemyFactory::create(type, spec));
    }
    return true;
}

BattleRun::BattleRun(const BattleRun& other) : config(other.config), chordCatalog(other.chordCatalog),  buffCatalog(other.buffCatalog), knockbackMultiplier(other.knockbackMultiplier), slowMultiplier(other.slowMultiplier), activeEnemies(), baseHp(other.baseHp), score(other.score), combo(other.combo), gold(other.gold), rng(other.rng) {
    for (const auto& enemy : other.activeEnemies) { activeEnemies.push_back(enemy->clone()); }
}

void swap(BattleRun& first, BattleRun& second) noexcept { 
    using std::swap;
    swap(first.config, second.config);
    swap(first.chordCatalog, second.chordCatalog);
    swap(first.buffCatalog, second.buffCatalog);
    swap(first.knockbackMultiplier, second.knockbackMultiplier);
    swap(first.slowMultiplier, second.slowMultiplier);
    swap(first.activeEnemies, second.activeEnemies);
    swap(first.baseHp, second.baseHp);
    swap(first.score, second.score);
    swap(first.combo, second.combo);
    swap(first.gold, second.gold);
    swap(first.rng, second.rng);
}

BattleRun& BattleRun::operator=(BattleRun other) {
    swap(*this, other); return *this;
}

void BattleRun::loadBuffs(const std::string& buffsPath)
{
    std::ifstream buffsFile(buffsPath);
    if (!buffsFile.is_open()) throw DataLoadException("Cannot open " + buffsPath);
    nlohmann::json buffsJson;
    buffsFile >> buffsJson;
    const auto& buffList = buffsJson["buffs"];
    if (buffList.empty()) throw DataLoadException("Buff JSON data cannot be empty");

    buffCatalog.clear();
    for (const auto& item : buffList) {
        BuffOffer offer;
        offer.id = item["id"].get<std::string>();
        offer.name = item["name"].get<std::string>();
        offer.cost = item["cost"].get<int>();
        offer.power = item["power"].get<double>();
        buffCatalog.add(offer);
    }
}
std::string BattleRun::buyBuff(const std::string& buffId)
{
    for (const auto& offer : buffCatalog.getAll()) {
        if (offer.id == buffId) {
            if (gold < offer.cost) {
                throw GameplayException("Not enough gold to buy this buff.");
            }
            gold -= offer.cost;
            auto strategy = createBuffStrategy(offer);
            strategy->apply(baseHp, config.getStartingBaseHp(), knockbackMultiplier, slowMultiplier);
            return "Bought buff: " + offer.name + " (Cost: " + std::to_string(offer.cost) + ", Power: " + std::to_string(offer.power) + ")";
        }
    }
    throw GameplayException("Buff ID not found: " + buffId);
}