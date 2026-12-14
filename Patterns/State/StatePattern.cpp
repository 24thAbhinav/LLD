
#include <iostream>
using namespace std;


class OrderState {
public:
    virtual OrderState* confirm() = 0;
    virtual OrderState* ship() = 0;
    virtual OrderState* deliver() = 0;

    virtual ~OrderState() {}
};


class DeliveredState : public OrderState {
public:
    OrderState* confirm() override {
        cout << "Cannot confirm a delivered order\n";
        return nullptr;
    }

    OrderState* ship() override {
        cout << "Cannot ship a delivered order\n";
        return nullptr;
    }

    OrderState* deliver() override {
        cout << "Already delivered\n";
        return nullptr;
    }
};

class ShippedState : public OrderState {
public:
    OrderState* confirm() override {
        cout << "Already confirmed\n";
        return nullptr;
    }

    OrderState* ship() override {
        cout << "Already shipped\n";
        return nullptr;
    }

    OrderState* deliver() override {
        cout << "Order delivered\n";
        return new DeliveredState();
    }
};

class ConfirmedState : public OrderState {
public:
    OrderState* confirm() override {
        cout << "Already confirmed\n";
        return nullptr;
    }

    OrderState* ship() override {
        cout << "Order shipped\n";
        return new ShippedState();
    }

    OrderState* deliver() override {
        cout << "Cannot deliver an unshipped order\n";
        return nullptr;
    }
};

class PendingState : public OrderState {
public:
    OrderState* confirm() override {
        cout << "Order confirmed\n";
        return new ConfirmedState();
    }

    OrderState* ship() override {
        cout << "Cannot ship an unconfirmed order\n";
        return nullptr;
    }

    OrderState* deliver() override {
        cout << "Cannot deliver a pending order\n";
        return nullptr;
    }
};







class Order{
    private:
    OrderState* state;

    void transition(OrderState* nextState){
        if (nextState!=nullptr){
            delete state;
            state=nextState;
        }
    }

    public:
    Order(){
        state=new PendingState();
    }

    void confirm() {
        transition(state->confirm());
    }

    void ship() {
        transition(state->ship());
    }

    void deliver() {
        transition(state->deliver());
    }

    ~Order() {
        delete state;
    }

    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;
};


int main(){

    Order* newOrder= new Order();

    newOrder->confirm();
    newOrder->ship();
    newOrder->deliver();

    return 0;
}