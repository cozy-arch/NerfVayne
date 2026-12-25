#include "BuffStrategy.h"
#include "Catalog.h"
#include "GameExceptions.h"

void HealBaseStrategy::apply(int& baseHp, int maxHp, double& , double& ) const {
    baseHp = clampValue(baseHp + healAmount, 0, maxHp);
}
std::string HealBaseStrategy::getDescription() const { return "Restores " + std::to_string(healAmount) + " base HP"; }

void KnockbackBoostStrategy::apply(int& , int , double& knockbackMultiplier, double& ) const {
    knockbackMultiplier = clampValue(knockbackMultiplier * multiplier, 0.5, 4.0);
}
std::string KnockbackBoostStrategy::getDescription() const { return "Boosts knockback multiplier"; }

void SlowWaveStrategy::apply(int& , int , double& , double& slowMultiplier) const {
    slowMultiplier = clampValue(slowMultiplier * slowFactor, 0.25, 1.0);
}
std::string SlowWaveStrategy::getDescription() const { return "Slows incoming enemies (Captain Slow!)"; }


std::unique_ptr<BuffStrategy> createBuffStrategy(const BuffOffer& offer) {
    if (offer.id == "heal") {
        return std::make_unique<HealBaseStrategy>(static_cast<int>(offer.power));
    } else if (offer.id == "knockback") {
        return std::make_unique<KnockbackBoostStrategy>(offer.power);
    } else if (offer.id == "JamesMay") {
        return std::make_unique<SlowWaveStrategy>(offer.power);
    } else {
        throw GameException("Unknown buff strategy ID: " + offer.id);
    }
}