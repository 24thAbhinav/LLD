#include <iostream>
#include <string>

using namespace std;

class Projector {
public:
    void on() {
        cout << "Projector on\n";
    }
};

class SoundSystem {
public:
    void on() {
        cout << "Sound on\n";
    }
};

class MoviePlayer {
public:
    void play(const string& movie) {
        cout << "Playing " << movie << "\n";
    }
};

class HomeTheaterFacade {
public:
    HomeTheaterFacade(Projector& projector,
                      SoundSystem& sound,
                      MoviePlayer& player)
        : projector_(projector), sound_(sound), player_(player) {}

    void watchMovie(const string& movie) {
        projector_.on();
        sound_.on();
        player_.play(movie);
    }

private:
    Projector& projector_;
    SoundSystem& sound_;
    MoviePlayer& player_;
};

int main() {
    Projector projector;
    SoundSystem sound;
    MoviePlayer player;
    HomeTheaterFacade theater(projector, sound, player);
    theater.watchMovie("Inception");
}
