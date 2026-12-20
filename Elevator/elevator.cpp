
#include <iostream>
#include <vector>
#include <set>
#include <climits>
#include <cstdlib>
#include <cmath>

using namespace std;

enum class RequestType {
    PICKUP,
    PICKDOWN,
    DESTINATION
};

enum class Direction {
    UP,
    DOWN,
    IDLE
};

// ---------------- REQUEST ----------------

class Request {
private:
    int floor;
    RequestType type;

public:
    Request(int floor, RequestType type)
        : floor(floor), type(type) {}

    int getFloor() const {
        return floor;
    }

    RequestType getType() const {
        return type;
    }
};

// Comparator required by std::set
struct RequestCompare {
    bool operator()(const Request& a, const Request& b) const {
        if (a.getFloor() != b.getFloor()) {
            return a.getFloor() < b.getFloor();
        }

        return a.getType() < b.getType();
    }
};

// ---------------- ELEVATOR ----------------

class Elevator {
private:
    int currentFloor;
    Direction direction;

    set<Request, RequestCompare> requests;

public:
    Elevator(int currentFloor, Direction direction)
        : currentFloor(currentFloor), direction(direction) {}

    int getCurrentFloor() const {
        return currentFloor;
    }

    Direction getDirection() const {
        return direction;
    }

    bool addRequest(const Request& req) {
        if (req.getFloor() < 0 || req.getFloor() > 9) {
            cout << "Floor out of bounds\n";
            return false;
        }

        auto result = requests.insert(req);

        return result.second;
    }

    // Checks whether a request at the current floor
    // should be served in the current direction.
    bool shouldStop() const {
        for (const auto& request : requests) {
            if (request.getFloor() != currentFloor) {
                continue;
            }

            if (request.getType() == RequestType::DESTINATION) {
                return true;
            }

            if (direction == Direction::UP &&
                request.getType() == RequestType::PICKUP) {
                return true;
            }

            if (direction == Direction::DOWN &&
                request.getType() == RequestType::PICKDOWN) {
                return true;
            }
        }

        return false;
    }

    // Remove only requests that this elevator can serve
    // at its current floor.
    void removeCurrentFloorRequests() {
        for (auto it = requests.begin(); it != requests.end();) {
            bool shouldRemove = false;

            if (it->getFloor() == currentFloor) {
                if (it->getType() == RequestType::DESTINATION) {
                    shouldRemove = true;
                }
                else if (
                    direction == Direction::UP &&
                    it->getType() == RequestType::PICKUP
                ) {
                    shouldRemove = true;
                }
                else if (
                    direction == Direction::DOWN &&
                    it->getType() == RequestType::PICKDOWN
                ) {
                    shouldRemove = true;
                }
            }

            if (shouldRemove) {
                it = requests.erase(it);
            } else {
                ++it;
            }
        }
    }

    // Checks whether any request exists ahead
    // of the elevator in its current direction.
    bool hasRequestsAhead() const {
        for (const auto& request : requests) {
            if (direction == Direction::UP &&
                request.getFloor() > currentFloor) {
                return true;
            }

            if (direction == Direction::DOWN &&
                request.getFloor() < currentFloor) {
                return true;
            }
        }

        return false;
    }

    void step() {

        // Case 1: No pending requests
        if (requests.empty()) {
            direction = Direction::IDLE;
            return;
        }

        // Case 2: Elevator is idle.
        // Find the nearest request and choose a direction.
        if (direction == Direction::IDLE) {

            auto nearest = requests.begin();
            int minDistance = INT_MAX;

            for (auto it = requests.begin(); it != requests.end(); ++it) {

                int distance = abs(it->getFloor() - currentFloor);

                if (distance < minDistance) {
                    minDistance = distance;
                    nearest = it;
                }
            }

            // Nearest request is on the current floor.
            if (nearest->getFloor() == currentFloor) {

                if (nearest->getType() == RequestType::DESTINATION) {
                    requests.erase(nearest);

                    if (requests.empty()) {
                        return;
                    }

                    // Re-evaluate remaining requests next tick.
                    return;
                }

                direction =
                    (nearest->getType() == RequestType::PICKUP)
                    ? Direction::UP
                    : Direction::DOWN;
            }
            else {
                direction =
                    (nearest->getFloor() > currentFloor)
                    ? Direction::UP
                    : Direction::DOWN;
            }
        }

        // Case 3: Serve matching requests at current floor.
        if (shouldStop()) {
            cout << "Elevator stopped at floor "
                 << currentFloor << endl;

            removeCurrentFloorRequests();

            if (requests.empty()) {
                direction = Direction::IDLE;
            }

            return;
        }

        // Case 4: No requests ahead.
        // Reverse direction.
        if (!hasRequestsAhead()) {

            direction =
                (direction == Direction::UP)
                ? Direction::DOWN
                : Direction::UP;

            return;
        }

        // Case 5: Move one floor.
        if (direction == Direction::UP) {
            currentFloor++;
        }
        else if (direction == Direction::DOWN) {
            currentFloor--;
        }
    }
};

// ---------------- STRATEGY INTERFACE ----------------

class ElevatorSelectionStrategy {
public:
    virtual Elevator* selectElevator(
        const Request& request,
        const vector<Elevator*>& elevators
    ) = 0;

    virtual ~ElevatorSelectionStrategy() = default;
};

// ---------------- NEAREST ELEVATOR STRATEGY ----------------

class NearestElevatorStrategy : public ElevatorSelectionStrategy {
public:
    Elevator* selectElevator(
        const Request& request,
        const vector<Elevator*>& elevators
    ) override {

        Elevator* best = nullptr;
        int minDistance = INT_MAX;

        for (auto elevator : elevators) {

            int distance = abs(
                request.getFloor() - elevator->getCurrentFloor()
            );

            if (distance < minDistance) {
                minDistance = distance;
                best = elevator;
            }
        }

        return best;
    }
};

// ---------------- DIRECTION-AWARE STRATEGY ----------------

class DirectionAwareStrategy : public ElevatorSelectionStrategy {
public:
    Elevator* selectElevator(
        const Request& request,
        const vector<Elevator*>& elevators
    ) override {

        Elevator* best = nullptr;
        int minDistance = INT_MAX;

        int target = request.getFloor();

        for (auto elevator : elevators) {

            int current = elevator->getCurrentFloor();
            Direction dir = elevator->getDirection();

            int distance = abs(target - current);

            bool suitable = false;

            if (dir == Direction::IDLE) {
                suitable = true;
            }
            else if (
                request.getType() == RequestType::PICKUP &&
                dir == Direction::UP &&
                target >= current
            ) {
                suitable = true;
            }
            else if (
                request.getType() == RequestType::PICKDOWN &&
                dir == Direction::DOWN &&
                target <= current
            ) {
                suitable = true;
            }

            if (suitable && distance < minDistance) {
                minDistance = distance;
                best = elevator;
            }
        }

        // No suitable elevator: fallback to nearest.
        if (best == nullptr) {
            NearestElevatorStrategy nearest;
            return nearest.selectElevator(request, elevators);
        }

        return best;
    }
};

// ---------------- ELEVATOR CONTROLLER ----------------

class ElevatorController {
private:
    vector<Elevator*> elevators;
    ElevatorSelectionStrategy* strategy;

public:
    ElevatorController(
        const vector<Elevator*>& elevators,
        ElevatorSelectionStrategy* strategy
    )
        : elevators(elevators), strategy(strategy) {}

    void setStrategy(ElevatorSelectionStrategy* newStrategy) {
        strategy = newStrategy;
    }

    bool requestElevator(int floor, RequestType type) {

        if (floor < 0 || floor > 9 || strategy == nullptr) {
            return false;
        }

        Request request(floor, type);

        Elevator* selected =
            strategy->selectElevator(request, elevators);

        if (selected == nullptr) {
            return false;
        }

        return selected->addRequest(request);
    }

    void step() {
        for (auto elevator : elevators) {
            elevator->step();
        }
    }
};

// ---------------- MAIN ----------------

int main() {

    // Create elevators
    Elevator e1(0, Direction::IDLE);
    Elevator e2(5, Direction::IDLE);
    Elevator e3(9, Direction::IDLE);

    // Register elevators
    vector<Elevator*> elevators = {
        &e1,
        &e2,
        &e3
    };

    // Create selection strategy
    DirectionAwareStrategy strategy;

    // Create controller
    ElevatorController controller(elevators, &strategy);

    // External / Hall requests

    // Passenger at floor 3 wants to go UP
    controller.requestElevator(3, RequestType::PICKUP);

    // Passenger at floor 8 wants to go DOWN
    controller.requestElevator(8, RequestType::PICKDOWN);

    // Internal / Destination requests

    // Passenger inside elevator 2 wants to go to floor 7
    e2.addRequest(Request(7, RequestType::DESTINATION));

    // Passenger inside elevator 3 wants to go to floor 2
    e3.addRequest(Request(2, RequestType::DESTINATION));

    // Run simulation
    for (int i = 1; i <= 20; i++) {

        cout << "\n========== TICK " << i << " ==========\n";

        controller.step();

        cout << "Elevator 1: Floor "
             << e1.getCurrentFloor() << endl;

        cout << "Elevator 2: Floor "
             << e2.getCurrentFloor() << endl;

        cout << "Elevator 3: Floor "
             << e3.getCurrentFloor() << endl;
    }

    return 0;
}
