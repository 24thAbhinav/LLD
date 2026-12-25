#include <iostream>

using namespace std;

class Command {
public:
    virtual void execute() = 0;
    virtual ~Command() = default;
};

class Light {
public:
    void turnOn() {
        cout << "Light is on\n";
    }
};

class TurnOnCommand : public Command {
public:
    explicit TurnOnCommand(Light& light) : light_(light) {}

    void execute() override {
        light_.turnOn();
    }

private:
    Light& light_;
};

class RemoteButton {
public:
    explicit RemoteButton(Command& command) : command_(command) {}

    void press() {
        command_.execute();
    }

private:
    Command& command_;
};

int main() {
    Light light;
    TurnOnCommand turnOn(light);
    RemoteButton button(turnOn);
    button.press();
}
