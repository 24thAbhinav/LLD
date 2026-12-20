
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <chrono>
#include <cmath>

using namespace std;



enum class VehicleType {
    CAR,
    MOTORCYCLE,
    TRUCK
};

enum class SpotSize {
    SMALL,
    MEDIUM,
    LARGE
};



class Vehicle {
protected:
    string vehicleNumber;

public:
    Vehicle(string vehicleNumber)
        : vehicleNumber(vehicleNumber) {}

    string getVehicleNumber() const {
        return vehicleNumber;
    }

    virtual VehicleType getVehicleType() const = 0;

    virtual ~Vehicle() = default;
};

class Car : public Vehicle {
public:
    Car(string number) : Vehicle(number) {}

    VehicleType getVehicleType() const override {
        return VehicleType::CAR;
    }
};

class Motorcycle : public Vehicle {
public:
    Motorcycle(string number) : Vehicle(number) {}

    VehicleType getVehicleType() const override {
        return VehicleType::MOTORCYCLE;
    }
};

class Truck : public Vehicle {
public:
    Truck(string number) : Vehicle(number) {}

    VehicleType getVehicleType() const override {
        return VehicleType::TRUCK;
    }
};



class VehicleFactory {
public:
    static Vehicle* createVehicle(
        VehicleType type,
        string vehicleNumber
    ) {
        if (type == VehicleType::CAR)
            return new Car(vehicleNumber);

        if (type == VehicleType::MOTORCYCLE)
            return new Motorcycle(vehicleNumber);

        if (type == VehicleType::TRUCK)
            return new Truck(vehicleNumber);

        return nullptr;
    }
};



class ParkingSpot {
private:
    string spotId;
    SpotSize size;
    Vehicle* occupant;

public:
    ParkingSpot(string spotId, SpotSize size)
        : spotId(spotId), size(size), occupant(nullptr) {}

    string getSpotId() const {
        return spotId;
    }

    SpotSize getSize() const {
        return size;
    }

    bool isOccupied() const {
        return occupant != nullptr;
    }

    bool canFitVehicle(Vehicle* vehicle) const {
        if (vehicle == nullptr)
            return false;

        VehicleType type = vehicle->getVehicleType();

        if (type == VehicleType::MOTORCYCLE)
            return true;

        if (type == VehicleType::CAR)
            return size == SpotSize::MEDIUM ||
                   size == SpotSize::LARGE;

        if (type == VehicleType::TRUCK)
            return size == SpotSize::LARGE;

        return false;
    }

    bool parkVehicle(Vehicle* vehicle) {
        if (isOccupied() || !canFitVehicle(vehicle))
            return false;

        occupant = vehicle;
        return true;
    }

    void freeSpot() {
        occupant = nullptr;
    }
};



class ParkingFloor {
private:
    int floorId;
    vector<ParkingSpot*> parkingSpots;

public:
    ParkingFloor(int floorId)
        : floorId(floorId) {}

    void addSpot(ParkingSpot* spot) {
        parkingSpots.push_back(spot);
    }

    ParkingSpot* findAvailableSpot(Vehicle* vehicle) {
        for (ParkingSpot* spot : parkingSpots) {
            if (!spot->isOccupied() &&
                spot->canFitVehicle(vehicle)) {
                return spot;
            }
        }

        return nullptr;
    }

    int getFloorId() const {
        return floorId;
    }

    ~ParkingFloor() {
        for (ParkingSpot* spot : parkingSpots)
            delete spot;
    }
};



class ParkingLot {
private:
    vector<ParkingFloor*> floors;

public:
    void addFloor(ParkingFloor* floor) {
        floors.push_back(floor);
    }

    ParkingSpot* findAvailableSpot(Vehicle* vehicle) {
        for (ParkingFloor* floor : floors) {
            ParkingSpot* spot =
                floor->findAvailableSpot(vehicle);

            if (spot != nullptr)
                return spot;
        }

        return nullptr;
    }

    ~ParkingLot() {
        for (ParkingFloor* floor : floors)
            delete floor;
    }
};



class ParkingTicket {
private:
    string ticketId;
    Vehicle* vehicle;
    ParkingSpot* spot;

    chrono::system_clock::time_point entryTime;
    chrono::system_clock::time_point exitTime;

    bool active;

public:
    ParkingTicket(
        string ticketId,
        Vehicle* vehicle,
        ParkingSpot* spot
    )
        : ticketId(ticketId),
          vehicle(vehicle),
          spot(spot),
          entryTime(chrono::system_clock::now()),
          active(true) {}

    string getTicketId() const {
        return ticketId;
    }

    Vehicle* getVehicle() const {
        return vehicle;
    }

    ParkingSpot* getSpot() const {
        return spot;
    }

    chrono::system_clock::time_point getEntryTime() const {
        return entryTime;
    }

    bool isActive() const {
        return active;
    }

    void markExit() {
        exitTime = chrono::system_clock::now();
        active = false;
    }
};



class PricingStrategy {
public:
    virtual double calculateFee(ParkingTicket* ticket) = 0;

    virtual ~PricingStrategy() = default;
};

class HourlyPricingStrategy : public PricingStrategy {
public:
    double calculateFee(ParkingTicket* ticket) override {
        auto now = chrono::system_clock::now();

        auto duration = chrono::duration_cast<
            chrono::minutes
        >(now - ticket->getEntryTime());


        double hours = max(
            1.0,
            ceil(duration.count() / 60.0)
        );

        SpotSize size = ticket->getSpot()->getSize();

        double rate = 0;

        if (size == SpotSize::SMALL)
            rate = 20;

        else if (size == SpotSize::MEDIUM)
            rate = 40;

        else if (size == SpotSize::LARGE)
            rate = 60;

        return hours * rate;
    }
};



class PaymentStrategy {
public:
    virtual bool pay(double amount) = 0;

    virtual ~PaymentStrategy() = default;
};

class CashPayment : public PaymentStrategy {
public:
    bool pay(double amount) override {
        cout << "Collecting cash: Rs. " << amount << endl;
        return true;
    }
};

class CardPayment : public PaymentStrategy {
public:
    bool pay(double amount) override {
        cout << "Processing card payment: Rs. "
             << amount << endl;


        return true;
    }
};



class ParkingManager {
private:
    static ParkingManager* instance;
    ParkingLot* parkingLot;
    PricingStrategy* pricingStrategy;

    unordered_map<string, ParkingTicket*> tickets;

    int ticketCounter;

     ParkingManager(
        ParkingLot* parkingLot,
        PricingStrategy* pricingStrategy
    )
        : parkingLot(parkingLot),
          pricingStrategy(pricingStrategy),
          ticketCounter(1) {}


public:
   static ParkingManager* getInstance(ParkingLot* parkingLot,PricingStrategy* pricingStrategy){
    if (instance==nullptr){
        instance= new ParkingManager(parkingLot,pricingStrategy);
    }
    return instance;
   }

    ParkingTicket* parkVehicle(Vehicle* vehicle) {
        if (vehicle == nullptr)
            return nullptr;

        ParkingSpot* spot =
            parkingLot->findAvailableSpot(vehicle);

        if (spot == nullptr) {
            cout << "No suitable parking spot available\n";
            return nullptr;
        }

        if (!spot->parkVehicle(vehicle))
            return nullptr;

        string id = "TICKET_" +
                    to_string(ticketCounter++);

        ParkingTicket* ticket =
            new ParkingTicket(id, vehicle, spot);

        tickets[id] = ticket;

        cout << "Vehicle parked successfully\n";
        cout << "Ticket ID: " << id << endl;
        cout << "Spot ID: " << spot->getSpotId() << endl;

        return ticket;
    }

    bool unparkVehicle(
        string ticketId,
        string vehicleNumber,
        PaymentStrategy* paymentStrategy
    ) {
        auto it = tickets.find(ticketId);

        if (it == tickets.end()) {
            cout << "Invalid ticket\n";
            return false;
        }

        ParkingTicket* ticket = it->second;

        if (!ticket->isActive()) {
            cout << "Ticket already used\n";
            return false;
        }


        if (ticket->getVehicle()->getVehicleNumber()
            != vehicleNumber) {
            cout << "Vehicle does not match ticket\n";
            return false;
        }

        if (paymentStrategy == nullptr)
            return false;

        double fee = pricingStrategy->calculateFee(ticket);

        cout << "Parking fee: Rs. " << fee << endl;


        if (!paymentStrategy->pay(fee)) {
            cout << "Payment failed\n";
            return false;
        }

        ticket->getSpot()->freeSpot();
        ticket->markExit();

        cout << "Vehicle exited successfully\n";

        return true;
    }

    ~ParkingManager() {
        for (auto& entry : tickets)
            delete entry.second;
    }
};

ParkingManager* ParkingManager::instance = nullptr;

int main() {

    ParkingLot* lot = new ParkingLot();


    ParkingFloor* floor1 = new ParkingFloor(1);
    ParkingFloor* floor2 = new ParkingFloor(2);


    floor1->addSpot(
        new ParkingSpot("F1-S1", SpotSize::SMALL)
    );

    floor1->addSpot(
        new ParkingSpot("F1-M1", SpotSize::MEDIUM)
    );

    floor1->addSpot(
        new ParkingSpot("F1-L1", SpotSize::LARGE)
    );

    floor2->addSpot(
        new ParkingSpot("F2-M1", SpotSize::MEDIUM)
    );

    floor2->addSpot(
        new ParkingSpot("F2-L1", SpotSize::LARGE)
    );

    lot->addFloor(floor1);
    lot->addFloor(floor2);


    PricingStrategy* pricing =
        new HourlyPricingStrategy();


    ParkingManager* manager =
        ParkingManager::getInstance(lot, pricing);


    Vehicle* car = VehicleFactory::createVehicle(
        VehicleType::CAR,
        "DL01AB1234"
    );


    ParkingTicket* ticket =
        manager->parkVehicle(car);

    if (ticket != nullptr) {

        PaymentStrategy* payment =
            new CashPayment();


        manager->unparkVehicle(
            ticket->getTicketId(),
            "DL01AB1234",
            payment
        );

        delete payment;
    }


    delete manager;
    delete pricing;
    delete lot;
    delete car;

    return 0;
}
