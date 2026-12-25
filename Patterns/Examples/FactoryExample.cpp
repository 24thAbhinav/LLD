#include <iostream>
#include <memory>
#include <string>

using namespace std;

class Notification {
public:
    virtual void send(const string& message) = 0;
    virtual ~Notification() = default;
};

class EmailNotification : public Notification {
public:
    void send(const string& message) override {
        cout << "Email: " << message << '\n';
    }
};

class SmsNotification : public Notification {
public:
    void send(const string& message) override {
        cout << "SMS: " << message << '\n';
    }
};

enum class NotificationType {
    Email,
    Sms
};

class NotificationFactory {
public:
    static unique_ptr<Notification> create(NotificationType type) {
        if (type == NotificationType::Email) {
            return make_unique<EmailNotification>();
        }

        return make_unique<SmsNotification>();
    }
};

int main() {
    auto email = NotificationFactory::create(NotificationType::Email);
    auto sms = NotificationFactory::create(NotificationType::Sms);

    email->send("Build completed");
    sms->send("Build completed");
}
