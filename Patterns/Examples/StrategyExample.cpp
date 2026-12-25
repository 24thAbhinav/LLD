#include <iostream>
#include <memory>
#include <utility>

using namespace std;

class TalkBehavior {
public:
    virtual void talk() const = 0;
    virtual ~TalkBehavior() = default;
};

class NormalTalk : public TalkBehavior {
public:
    void talk() const override {
        cout << "Hello\n";
    }
};

class NoTalk : public TalkBehavior {
public:
    void talk() const override {
        cout << "...\n";
    }
};

class Robot {
public:
    explicit Robot(unique_ptr<TalkBehavior> talk)
        : talk_(std::move(talk)) {}

    void talk() const {
        talk_->talk();
    }

    void setTalkBehavior(unique_ptr<TalkBehavior> talk) {
        talk_ = std::move(talk);
    }

private:
    unique_ptr<TalkBehavior> talk_;
};

int main() {
    Robot robot(make_unique<NormalTalk>());
    robot.talk();

    robot.setTalkBehavior(make_unique<NoTalk>());
    robot.talk();
}
