# State Pattern

## Intent

The State pattern represents behavior for a context as separate state objects. The context delegates state-dependent work to its current state, and a transition replaces that state with another concrete state.

The source note describes a traffic light where the red, yellow, and green states have a composition relationship with the traffic-light context. The context owns or references the current state and can ask it to transition to the next state.

```mermaid
classDiagram
    class TrafficLight {
        -state: State
        +setState(state)
        +next()
    }
    class State {
        <<interface>>
        +next(context)
    }
    class RedState {
        +next(context)
    }
    class YellowState {
        +next(context)
    }
    class GreenState {
        +next(context)
    }

    TrafficLight o-- State : composes current state
    State <|.. RedState
    State <|.. YellowState
    State <|.. GreenState
    State --> TrafficLight : changes state
```

## Benefits

- Keeps state-specific behavior together instead of growing one large conditional.
- Makes transitions explicit and easy to extend with another state.
- Lets the context keep a stable API while its behavior changes at runtime.

## Repository Example

[`Examples/StatePattern.cpp`](Examples/StatePattern.cpp) demonstrates the same pattern with an order context and `PendingState`, `ConfirmedState`, `ShippedState`, and `DeliveredState` objects.

## Example

The State example is kept in the shared examples directory so every pattern has the same navigation path.
