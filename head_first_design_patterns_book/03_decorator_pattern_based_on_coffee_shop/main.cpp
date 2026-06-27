#include <iostream>
#include <string>
#include <vector>
#include <format>
#include <memory>

// Interfaces
class Beverage {
public:
    virtual std::string GetDescription() = 0;
    virtual float GetCost() = 0;
    virtual ~Beverage() = default;
};

// Implementations
class Espresso : public Beverage {
public:
    std::string GetDescription() override {
        return "espresso";
    };

    float GetCost() override {
        return 50;
    };
};

class Cappuccino : public Beverage {
public:
    std::string GetDescription() override {
        return "cappuccino";
    };

    float GetCost() override {
        return 75;
    };
};

class OatMilk : public Beverage {
    std::unique_ptr<Beverage> beverage;

public:
    explicit OatMilk(std::unique_ptr<Beverage> beverage) : beverage(std::move(beverage)) {};
    
    std::string GetDescription() override {
        return beverage->GetDescription() + ", oat milk";
    };

    float GetCost() override {
        return beverage->GetCost() + 5;
    };
};

class AlmondMilk : public Beverage {
    std::unique_ptr<Beverage> beverage;

public:
    explicit AlmondMilk(std::unique_ptr<Beverage> beverage) : beverage(std::move(beverage)) {};
    
    std::string GetDescription() override {
        return beverage->GetDescription() + ", almond milk";
    };

    float GetCost() override {
        return beverage->GetCost() + 10;
    };
};

int main() {
    auto beverage0 = std::make_unique<Espresso>();
    auto beverage1 = std::make_unique<OatMilk>(std::make_unique<Espresso>());
    auto beverage2 = std::make_unique<AlmondMilk>(std::make_unique<Cappuccino>());

    std::cout << beverage0->GetDescription() << " for " << beverage0->GetCost() << std::endl;
    std::cout << beverage1->GetDescription() << " for " << beverage1->GetCost() << std::endl;
    std::cout << beverage2->GetDescription() << " for " << beverage2->GetCost() << std::endl;

    return 0;
}
