# Command Pattern

## Intent

The Command pattern turns a request into an object. That object can be stored, passed around, queued, logged, or invoked later without making the invoker depend on the receiver's concrete API.

## Roles

- **Client:** creates a concrete command and supplies its receiver.
- **Command:** defines the common operation, usually `execute()`.
- **ConcreteCommand:** translates `execute()` into a call on the receiver.
- **Invoker:** asks the command to execute without knowing the receiver details.
- **Receiver:** owns the real business operation.

```mermaid
classDiagram
    class Client
    class Command {
        <<interface>>
        +execute()
    }
    class ConcreteCommand {
        -receiver: Receiver
        +execute()
    }
    class Invoker {
        -command: Command
        +setCommand(command)
        +invoke()
    }
    class Receiver {
        +action()
    }

    Client --> ConcreteCommand : creates
    ConcreteCommand ..|> Command : implements
    ConcreteCommand o-- Receiver : stores
    Invoker o-- Command : invokes
    ConcreteCommand --> Receiver : delegates to
```

The invoker can now work with any command implementing the same interface. This is useful for queues, undo/redo history, transactions, and menu or button actions.

## Example

[`Examples/CommandExample.cpp`](Examples/CommandExample.cpp) uses a remote button as the invoker and a light as the receiver.
