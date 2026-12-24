#include "EnemyTypes.h"

RunnerCat::RunnerCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_, double sprintThreshold_) : Enemy(name_, distanceToBase_, speed_, damage_, reward_, revealOneByOne_, sequence_), sprintThreshold(sprintThreshold_) {}

std::unique_ptr<Enemy> RunnerCat::clone() const { return std::make_unique<RunnerCat>(*this); }
double RunnerCat::effectiveKnockback(double baseKnockback) const { return baseKnockback * 1.2; }
void RunnerCat::printExtra(std::ostream& os) const { if (getDistance() < sprintThreshold) os << " [RUNNER - SPRINT]"; else os << " [RUNNER]"; }
double RunnerCat::effectiveSpeedMultiplier(double baseMultiplier) const { if (getDistance() < sprintThreshold) return baseMultiplier * 1.4; return baseMultiplier; }

ArmoredCat::ArmoredCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_ , double armorFactor_) : Enemy(name_, distanceToBase_, speed_, damage_, reward_, revealOneByOne_, sequence_), armorFactor(armorFactor_) {}
double ArmoredCat::effectiveKnockback(double baseKnockback) const { return baseKnockback * armorFactor; }
void ArmoredCat::printExtra(std::ostream& os) const { os << " [ARMOR x" << armorFactor << "]"; }
std::unique_ptr<Enemy> ArmoredCat::clone() const { return std::make_unique<ArmoredCat>(*this); }

BossCat::BossCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_ , double enrageSpeedBoost_) : Enemy(name_, distanceToBase_, speed_, damage_, reward_, revealOneByOne_, sequence_), enrageSpeedBoost(enrageSpeedBoost_) {}
double BossCat::effectiveKnockback(double baseKnockback) const { if (isEnraged()) return 0.0; return baseKnockback * 0.3; }
void BossCat::printExtra(std::ostream& os) const { if (isEnraged()) os << " [BOSS - ENRAGED]"; else os << " [BOSS]"; }
double BossCat::effectiveSpeedMultiplier(double baseMultiplier) const { if (isEnraged()) return baseMultiplier * enrageSpeedBoost; return baseMultiplier; }
bool BossCat::isEnraged() const { return getSequenceSize() > 0 && getCurrentStep() * 2 >= getSequenceSize(); }
std::unique_ptr<Enemy> BossCat::clone() const { return std::make_unique<BossCat>(*this); }




