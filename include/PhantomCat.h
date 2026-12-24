#ifndef PHANTOMCAT_H
#define PHANTOMCAT_H
#include "Enemy.h"

class PhantomCat : public Enemy {
    private:
        double phaseResistance;

    public:
        PhantomCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_ , double phaseResistance_);
        std::unique_ptr<Enemy> clone() const override;
        double effectiveKnockback(double baseKnockback) const override;
        static void registerInFactory();

    protected:
        void printExtra(std::ostream& os) const override;
        double effectiveSpeedMultiplier(double baseMultiplier) const override;
};

#endif