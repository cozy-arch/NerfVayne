#include <iostream>
#include <vector>
#include <string>
#include "BattleRun.h"
#include "Enemy.h"
#include "KeyChord.h"
#include "RunConfig.h"
#include "GameExceptions.h"
#include "PhantomCat.h"

int main() {
    try{
    int difficulty;
    std::string boss;
    int baseHp; unsigned int seed; int enemyCount;
    if (!(std::cin >> difficulty >> boss >> baseHp >> seed >> enemyCount)) 
        return 0;
    RunConfig config(difficulty, boss, baseHp, seed);
    std::cout << "Config: " << config << "\n";

    BattleRun run(config);
    PhantomCat::registerInFactory();
    if (!run.loadAndSpawnWave("assets/chords.json", "assets/enemies.json", enemyCount))
    {
        std::cout<<"error";
        return(1); //exit nu apeleaza destructori
    }
    run.loadBuffs("assets/buffs.json");
    BattleRun checkpoint(run);
    checkpoint = run;
    while (!run.isGameOver() && !run.isVictory()) {
        std::cout << run << "\n";
        int keyCount;
        if (!(std::cin >> keyCount) || keyCount == 0) 
            break;

        if (keyCount == -1) { std::string buffId; if (std::cin >> buffId) { try { std::cout << "Bought buff -> " << run.buyBuff(buffId) << "\n"; } catch (const GameplayException& e) { std::cout << e.what() << "\n"; } } continue; }

        std::vector<std::string> pressed;
        for (int i = 0; i < keyCount; ++i){
            std::string k; 
            if (std::cin >> k) 
                pressed.push_back(k);
        }
        //KeyChord input(0, pressed, keyCount);
        KeyChord input(pressed, keyCount);
        std::cout << "Pressed: " << input;
        if(input.isSimultaneous()){
            std::cout << " (SIMULTANEOUS!)";
        }
        std::cout << "\n";
        int hits = run.processInput(input);
        if(hits > 0)
            std::cout << "Hit " << hits << " enemies!\n";
        else
            std::cout << "Miss! Combo reset.\n";
        run.advanceTime(1.0);
    }
    if(run.isVictory())
        std::cout << "VICTORY!\n";
    else if (run.isGameOver())
        std::cout << "GAME OVER!\n";
    else
        std::cout << "Run Stopped.\n";
    std::cout << "Total enemies spawned: " << Enemy::getTotalSpawned() << "\n";
    return 0;
    }
    catch (const DataLoadException& e) { std::cerr << e.what() << "\n"; return 1; }
    catch (const InvalidConfigException& e) { std::cerr << e.what() << "\n"; return 1; }
    catch (const GameplayException& e) { std::cerr << e.what() << "\n"; return 1; }
    catch (const std::exception& e) { std::cerr << e.what() << "\n"; return 1; }
}
