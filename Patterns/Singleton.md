# Singleton Pattern

## Intent and Use Cases

Singleton restricts a class to one shared instance and provides a global access point to it. Typical use cases from the note include:

- Logging systems
- Database connections
- Configuration managers
- Any component that must have one shared object throughout the program

Singleton should be used deliberately: global state can make dependencies and tests harder to reason about.

## Double-Checked Locking

The lazy version creates the object only when `getInstance()` is first called. The first check avoids locking after initialization; the second check prevents two threads from constructing the object at the same time. In C++, the instance pointer must be atomic so the unsynchronized fast-path read does not race with publication.

```cpp
#include <iostream>
#include <mutex>
#include <atomic>

using namespace std;

class Singleton {
private:
    static atomic<Singleton*> instance;
    static mutex mtx;

    Singleton() {
        cout << "Singleton Constructor Called\n";
    }

public:
    static Singleton* getInstance() {
        // First check: avoid locking after initialization.
        Singleton* current = instance.load(memory_order_acquire);
        if (current == nullptr) {
            lock_guard<mutex> lock(mtx);

            // Second check: only one thread creates the instance.
            current = instance.load(memory_order_relaxed);
            if (current == nullptr) {
                current = new Singleton();
                instance.store(current, memory_order_release);
            }
        }

        return current;
    }
};

atomic<Singleton*> Singleton::instance{nullptr};
mutex Singleton::mtx;

int main() {
    Singleton* s1 = Singleton::getInstance();
    Singleton* s2 = Singleton::getInstance();

    // s1 == s2 is true.
    return 0;
}
```

This keeps the source note's double-checking idea while making publication explicit. A function-local static or `call_once` is often easier to maintain when the extra control is not needed.

## Eager Initialization

Eager initialization creates the instance during static initialization, before `getInstance()` is called.

```cpp
class Singleton {
private:
    static Singleton* instance;

    Singleton() {}

public:
    static Singleton* getInstance() {
        return instance;
    }
};

Singleton* Singleton::instance = new Singleton();
```

Eager initialization is appropriate when the singleton is lightweight, cheap to construct, definitely needed, and does not require expensive startup resources.

## Eager vs Lazy

| | Eager initialization | Lazy initialization |
| --- | --- | --- |
| Creation | During static initialization | On the first `getInstance()` call |
| Startup cost | Higher | Lower |
| Created if unused? | Yes | No |
| Simplicity | Simple | More complex |
| Good for | Lightweight objects | Expensive objects |

Simple rule: **eager means create at startup; lazy means create when first requested.**

## Example

[`Examples/SingletonExample.cpp`](Examples/SingletonExample.cpp) uses a function-local static logger instance for a compact, lazy Singleton example.
