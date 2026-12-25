#include <iostream>
#include <memory>
#include <string>
#include <utility>

using namespace std;

class Beverage {
public:
    virtual string description() const = 0;
    virtual double cost() const = 0;
    virtual ~Beverage() = default;
};

class Coffee : public Beverage {
public:
    string description() const override {
        return "Coffee";
    }

    double cost() const override {
        return 2.0;
    }
};

class BeverageDecorator : public Beverage {
protected:
    explicit BeverageDecorator(unique_ptr<Beverage> beverage)
        : beverage_(std::move(beverage)) {}

    unique_ptr<Beverage> beverage_;
};

class Milk : public BeverageDecorator {
public:
    explicit Milk(unique_ptr<Beverage> beverage)
        : BeverageDecorator(std::move(beverage)) {}

    string description() const override {
        return beverage_->description() + ", milk";
    }

    double cost() const override {
        return beverage_->cost() + 0.5;
    }
};

class Sugar : public BeverageDecorator {
public:
    explicit Sugar(unique_ptr<Beverage> beverage)
        : BeverageDecorator(std::move(beverage)) {}

    string description() const override {
        return beverage_->description() + ", sugar";
    }

    double cost() const override {
        return beverage_->cost() + 0.25;
    }
};

int main() {
    unique_ptr<Beverage> drink = make_unique<Coffee>();
    drink = make_unique<Milk>(std::move(drink));
    drink = make_unique<Sugar>(std::move(drink));

    cout << drink->description() << ": $" << drink->cost() << '\n';
}
