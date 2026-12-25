# Facade Pattern

## Intent

A Facade provides a simple entry point to a subsystem with many moving parts. The facade hides the subsystem's complexity from the client and coordinates the underlying operations.

This differs from Adapter:

- **Facade:** simplifies access to one subsystem.
- **Adapter:** translates one interface so two incompatible interfaces can interact.

## Structure

The subsystem classes remain responsible for their own work. The facade exposes a smaller API and delegates to them.

```mermaid
classDiagram
    class Client
    class Facade {
        +operation()
    }
    class Subsystem {
        +operation()
    }

    Client --> Facade : calls
    Facade --> Subsystem : coordinates
```

The Facade may coordinate several concrete subsystem objects; the generic `Subsystem` role keeps this conceptual diagram from inventing domain-specific class names. The client only depends on the simpler facade API.

## Principle of Least Knowledge

The note applies this principle to methods: a method should only talk to objects it knows directly. In practice, that means it may use:

- Methods that belong to the current object.
- Methods on objects held by the current object.
- Methods on objects passed as parameters.
- Methods on objects created by the current method.

Keeping those boundaries narrow reduces coupling and makes the subsystem easier to change behind the facade.

## Example

[`Examples/FacadeExample.cpp`](Examples/FacadeExample.cpp) starts a movie by coordinating a projector, sound system, and player behind one method.
