#include "EnemyFactory.h"
#include "EnemyTypes.h"
#include "GameExceptions.h"
#include <utility>

std::map<std::string, EnemyFactory::Creator>& EnemyFactory::getRegistry() {
    static std::map<std::string, Creator> registry; return registry;
}

void EnemyFactory::registerType(const std::string& typeName, Creator creator) {
    getRegistry()[typeName] = std::move(creator);
}

std::unique_ptr<Enemy> EnemyFactory::create(const std::string& typeName, const EnemySpec& spec) {
    auto it = getRegistry().find(typeName);
    if (it == getRegistry().end()) throw DataLoadException("Unknown enemy type: " + typeName);
    return it->second(spec);
}

void EnemyFactory::registerDefaultTypes() {
    registerType("runner", [](const EnemySpec& s) { return std::make_unique<RunnerCat>(s.name, s.distanceToBase, s.speed, s.damage, s.reward, s.revealOneByOne, s.sequence, s.specialParam); });
    registerType("armored", [](const EnemySpec& s) { return std::make_unique<ArmoredCat>(s.name, s.distanceToBase, s.speed, s.damage, s.reward, s.revealOneByOne, s.sequence, s.specialParam); });
    registerType("boss", [](const EnemySpec& s) { return std::make_unique<BossCat>(s.name, s.distanceToBase, s.speed, s.damage, s.reward, s.revealOneByOne, s.sequence, s.specialParam); });
}