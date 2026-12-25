# Decorator Pattern

## Intent

The Decorator pattern adds responsibilities to an object by wrapping it. A decorator implements the same interface as the wrapped component, so decorators can be stacked without changing the client-facing type.

## Structure

- **Component:** common interface for the wrapped object and decorators.
- **ConcreteComponent:** the original object that provides the core behavior.
- **Decorator:** stores another component and forwards the common operation.
- **ConcreteDecorator:** adds behavior before or after forwarding the operation.

```mermaid
classDiagram
    class Component {
        <<interface>>
        +operation()
    }
    class ConcreteComponent {
        +operation()
    }
    class Decorator {
        <<abstract>>
        -component: Component
        +operation()
    }
    class ConcreteDecorator {
        +operation()
        +addedBehavior()
    }

    Component <|.. ConcreteComponent
    Component <|.. Decorator
    Decorator <|-- ConcreteDecorator
    Decorator o-- Component : wraps
```

Because the decorator preserves the component interface, the client can use the original object and every decorated version in the same way. Wrapping is composable: one concrete decorator can contain another decorator instead of duplicating all combinations of behavior in subclasses.

## Example

[`Examples/DecoratorExample.cpp`](Examples/DecoratorExample.cpp) adds milk and sugar to a coffee object through nested decorators.
