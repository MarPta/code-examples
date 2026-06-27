#include <iostream>
#include <string>
#include <memory>

// Universal behavior function
void Behave(const std::string& behavior) {
    std::cout << behavior << std::endl;
}

// Behavior interfaces
class FlyBehavior {
public:
    virtual void Fly() = 0;
};

class QuackBehavior {
public:
    virtual void Quack() = 0;
};

// Behavior implementations
class FlyWithWings : public FlyBehavior {
public:
    void Fly() override {
        std::cout << "Fly with wings." << std::endl;
    };
};

class FlyNoWay : public FlyBehavior {
public:
    void Fly() override {
        std::cout << "Fly no way." << std::endl;
    };
};

class NormalQuack : public QuackBehavior {
public:
    void Quack() override {
        std::cout << "Quack." << std::endl;
    };
};

class Squeak : public QuackBehavior {
public:
    void Quack() override {
        std::cout << "Squeak." << std::endl;
    };
};

class MuteQuack : public QuackBehavior {
public:
    void Quack() override {
        std::cout << "Can`t quack." << std::endl;
    };
};

// Generic duck
class Duck {
    std::shared_ptr<FlyBehavior> flyBehavior;
    std::shared_ptr<QuackBehavior> quackBehavior;

public:
    explicit Duck(std::shared_ptr<FlyBehavior> flyBehavior, std::shared_ptr<QuackBehavior> quackBehavior) :
        flyBehavior(flyBehavior), quackBehavior(quackBehavior) {}

    void Swim() {
        Behave("Swim.");
    }
    virtual void Display() = 0;
    void PerformFly() {
        flyBehavior->Fly();
    }
    void PerformQuack() {
        quackBehavior->Quack();
    }
};

// Specific ducks
class MallardDuck : public Duck {
public:
    using Duck::Duck;
    void Display() override {
        Behave("Display mallard duck.");
    }
};

class RedheadDuck : public Duck {
public:
    using Duck::Duck;
    void Display() override {
        Behave("Display redhead duck.");
    }
};

class RubberDuck : public Duck {
public:
    using Duck::Duck;
    void Display() override {
        Behave("Display rubber duck.");
    }
};

class DecoyDuck : public Duck {
public:
    using Duck::Duck;
    void Display() override {
        Behave("Display decoy duck.");
    }
};

int main() {
    auto flyWithWings = std::make_shared<FlyWithWings>();
    auto flyNoWay = std::make_shared<FlyNoWay>();
    auto normalQuack = std::make_shared<NormalQuack>();
    auto squeak = std::make_shared<Squeak>();
    auto muteQuack = std::make_shared<MuteQuack>();

    MallardDuck mallardDuck {flyWithWings, normalQuack};
    MallardDuck redheadDuck {flyWithWings, normalQuack};
    MallardDuck rubberDuck {flyNoWay, squeak};
    MallardDuck decoyDuck {flyNoWay, muteQuack};

    mallardDuck.PerformQuack();
    redheadDuck.PerformQuack();
    rubberDuck.PerformQuack();
    decoyDuck.PerformQuack();

    return 0;
}
