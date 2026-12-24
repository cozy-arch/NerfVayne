#include "PhantomCat.h"
#include "EnemyFactory.h"

PhantomCat::PhantomCat(const std::string& name_, double distanceToBase_, double speed_, int damage_, int reward_, bool revealOneByOne_, const std::vector<KeyChord>& sequence_ , double phaseResistance_) : Enemy(name_, distanceToBase_, speed_, damage_, reward_, revealOneByOne_, sequence_), phaseResistance(phaseResistance_) {}

std::unique_ptr<Enemy> PhantomCat::clone() const { return std::make_unique<PhantomCat>(*this); }
double PhantomCat::effectiveKnockback(double baseKnockback) const { return baseKnockback * phaseResistance; }    void PhantomCat::printExtra(std::ostream& os) const { os << " [PHANTOM]"; }
double PhantomCat::effectiveSpeedMultiplier(double baseMultiplier) const { if (getCurrentStep() + 1 >= getSequenceSize()) return baseMultiplier * 1.5; return baseMultiplier; }
void PhantomCat::registerInFactory() { EnemyFactory::registerType("phantom", [](const EnemySpec& s) { return std::make_unique<PhantomCat>(s.name, s.distanceToBase, s.speed, s.damage, s.reward, s.revealOneByOne, s.sequence, s.specialParam); }); }