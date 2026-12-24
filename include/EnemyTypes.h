#ifndef ENEMYTYPES_H
#define ENEMYTYPES_H
#include "Enemy.h"

class RunnerCat : public Enemy {
    private:
        double sprintThreshold;

    public:
        RunnerCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_ , double sprintThreshold_);
        std::unique_ptr<Enemy> clone() const override;
        double effectiveKnockback(double baseKnockback) const override;

    protected:
        void printExtra(std::ostream& os) const override;
        double effectiveSpeedMultiplier(double baseMultiplier) const override;
};

class ArmoredCat : public Enemy {
    private:
        double armorFactor;

    public:
        ArmoredCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_ , double armorFactor_);
        std::unique_ptr<Enemy> clone() const override;
        double effectiveKnockback(double baseKnockback) const override;
    
    protected:
        void printExtra(std::ostream& os) const override;
};

class BossCat : public Enemy {
    private:
        double enrageSpeedBoost;
    
    public:
        BossCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_ , double enrageSpeedBoost_);

        bool isEnraged() const;
        std::unique_ptr<Enemy> clone() const override;
        double effectiveKnockback(double baseKnockback) const override;
    
    protected:
        void printExtra(std::ostream& os) const override;
        double effectiveSpeedMultiplier(double baseMultiplier) const override;
};

#endif