# Strategy Pattern

## Intent

The Strategy pattern defines a family of algorithms or behaviors behind separate interfaces and lets a context choose or replace them at runtime. The context uses composition rather than inheriting from every possible behavior.

The source notes use a `Robot` with independent talking, walking, flying, and projecting behaviors. The robot can combine normal, non-talking, non-walking, non-flying, or other concrete strategies without changing the `Robot` class.

![Strategy behavior interfaces source sketch](assets/strategy-behaviors.png)

![Robot composition source sketch](assets/strategy-robot.png)

```mermaid
classDiagram
    class Robot {
        -talkable: Talkable
        -walkable: Walkable
        -flyable: Flyable
        -projectable: Projectable
        +talk()
        +walk()
        +fly()
        +project()
    }
    class Talkable {
        <<interface>>
        +talk()
    }
    class Walkable {
        <<interface>>
        +walk()
    }
    class Flyable {
        <<interface>>
        +fly()
    }
    class Projectable {
        <<interface>>
        +project()
    }
    class NormalTalk {
        +talk()
    }
    class NoTalk {
        +talk()
    }
    class NormalWalk {
        +walk()
    }
    class NoWalk {
        +walk()
    }
    class NormalFly {
        +fly()
    }
    class NoFly {
        +fly()
    }
    class NormalProject {
        +project()
    }
    class NoProject {
        +project()
    }

    Robot o-- Talkable : composes
    Robot o-- Walkable : composes
    Robot o-- Flyable : composes
    Robot o-- Projectable : composes
    Talkable <|.. NormalTalk
    Talkable <|.. NoTalk
    Walkable <|.. NormalWalk
    Walkable <|.. NoWalk
    Flyable <|.. NormalFly
    Flyable <|.. NoFly
    Projectable <|.. NormalProject
    Projectable <|.. NoProject
```

The key distinction is that the robot does not inherit from a behavior implementation. It holds behavior objects and delegates to whichever strategy it currently has.

## Example

[`Examples/StrategyExample.cpp`](Examples/StrategyExample.cpp) switches a robot's talking behavior at runtime through composition.
