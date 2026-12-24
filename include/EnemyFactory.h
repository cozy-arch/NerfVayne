#ifndef ENEMYFACTORY_H
#define ENEMYFACTORY_H
#include "Enemy.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct EnemySpec {
    std::string name;
    double distanceToBase = 0.0;
    double speed = 0.0;
    int damage = 0;
    int reward = 0;
    bool revealOneByOne = false;
    std::vector<KeyChord> sequence;
    double specialParam = 0.0;
    };

class EnemyFactory {

    public:
        using Creator = std::function<std::unique_ptr<Enemy>(const EnemySpec&)>;
        static void registerType(const std::string& typeName, Creator creator);
        static std::unique_ptr<Enemy> create(const std::string& typeName, const EnemySpec& spec);
        static void registerDefaultTypes();

        //neaparat ordinea asta ca altfel nu stie cine e creator
    private:
        static std::map<std::string, Creator>& getRegistry();
    
};

#endif