#ifndef BUFFSTRATEGY_H
#define BUFFSTRATEGY_H
#include <string>
#include <memory>

struct BuffOffer {
    std::string id;
    std::string name;
    int cost = 0;
    double power = 0.0;
};

class BuffStrategy {
    public:
        virtual ~BuffStrategy() = default;
        virtual void apply( int& baseHp, int maxHp, double& knockbackMultiplier, double& slowMultiplier ) const = 0;
        virtual std::string getDescription() const = 0;
    
};

class HealBaseStrategy : public BuffStrategy {
    private:
        int healAmount;
    
    public:
        explicit HealBaseStrategy(int healAmount_) : healAmount(healAmount_) {}
        void apply(int& baseHp, int maxHp, double& knockbackMultiplier, double& slowMultiplier) const override;
        std::string getDescription() const override;
        
};

class KnockbackBoostStrategy : public BuffStrategy {
    private:
        double multiplier;
    
    public:
        explicit KnockbackBoostStrategy(double multiplier_) : multiplier(multiplier_) {}
        void apply(int& baseHp, int maxHp, double& knockbackMultiplier, double& slowMultiplier) const override;
        std::string getDescription() const override;
        
};

class SlowWaveStrategy : public BuffStrategy {
    private:
        double slowFactor;
    
    public:
        explicit SlowWaveStrategy(double slowFactor_) : slowFactor(slowFactor_) {}
        void apply(int& baseHp, int maxHp, double& knockbackMultiplier, double& slowMultiplier) const override;
        std::string getDescription() const override;
        
};

std::unique_ptr<BuffStrategy> createBuffStrategy(const BuffOffer& offer);

#endif