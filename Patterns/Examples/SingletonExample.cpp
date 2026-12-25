#include <iostream>
#include <string>

using namespace std;

class Logger {
public:
    static Logger& instance() {
        static Logger logger;
        return logger;
    }

    void log(const string& message) {
        cout << message << '\n';
    }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger() = default;
};

int main() {
    Logger::instance().log("One shared logger instance");
}
