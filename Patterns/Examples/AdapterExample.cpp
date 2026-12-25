#include <iostream>

using namespace std;

class CelsiusSensor {
public:
    explicit CelsiusSensor(double celsius) : celsius_(celsius) {}

    double readCelsius() const {
        return celsius_;
    }

private:
    double celsius_;
};

class TemperatureTarget {
public:
    virtual double readFahrenheit() const = 0;
    virtual ~TemperatureTarget() = default;
};

class TemperatureAdapter : public TemperatureTarget {
public:
    explicit TemperatureAdapter(CelsiusSensor sensor)
        : sensor_(sensor) {}

    double readFahrenheit() const override {
        return sensor_.readCelsius() * 9.0 / 5.0 + 32.0;
    }

private:
    CelsiusSensor sensor_;
};

int main() {
    TemperatureAdapter adapter(CelsiusSensor(25.0));
    cout << adapter.readFahrenheit() << " F\n";
}
