# Adapter Pattern

## Intent

The Adapter pattern lets two otherwise incompatible interfaces work together. The client talks to the interface it already understands, while the adapter translates that request into the adaptee's interface.

The source note contains an object adapter and a class adapter. The object adapter is usually preferred because it uses composition instead of adding another inheritance relationship.

## Object Adapter

The adapter owns an `Adaptee` and implements the target interface expected by the client.

![Object adapter source sketch](assets/adapter-object.png)

```mermaid
classDiagram
    class Client
    class ITarget {
        <<interface>>
        +request()
    }
    class Adapter {
        -adaptee: Adaptee
        +request()
    }
    class Adaptee {
        +specificRequest()
    }

    Client --> ITarget : uses
    Adapter ..|> ITarget : implements
    Adapter o-- Adaptee : composes
    Adapter --> Adaptee : translates to
```

## Class Adapter

A class adapter uses inheritance to implement the target interface and reuse the adaptee implementation. This can be useful when the language and inheritance model allow it, but it couples the adapter to the adaptee's type hierarchy.

```mermaid
classDiagram
    class Client
    class ITarget {
        <<interface>>
        +request()
    }
    class ClassAdapter
    class Adaptee {
        +specificRequest()
    }

    Client --> ITarget : uses
    ClassAdapter ..|> ITarget : implements
    ClassAdapter --|> Adaptee : inherits
```

## Object vs Class Adapter

| Object adapter | Class adapter |
| --- | --- |
| Uses composition | Uses inheritance |
| Can adapt an object at runtime | Reuses behavior through the type hierarchy |
| Avoids multiple-inheritance constraints | Couples the adapter to the adaptee class |

The practical rule from the note is to prefer the object adapter when possible: favor composition when the adapter only needs to translate behavior.

## Example

[`Examples/AdapterExample.cpp`](Examples/AdapterExample.cpp) adapts a Celsius sensor to the Fahrenheit interface expected by a client.
