# Factory Pattern

## Intent

Factory patterns separate object creation from client or business logic. A factory decides which concrete class to instantiate and returns the product through an abstraction, so callers do not need to construct concrete products directly.

The source note groups factory techniques into three forms: Simple Factory, Factory Method, and Abstract Factory.

## Simple Factory

A Simple Factory centralizes a creation decision in one object or function. It is a useful starting point, but it is not itself a GoF pattern because the factory is usually a single creation method rather than a polymorphic hierarchy.

![Simple factory source sketch](assets/factory-simple-a.png)

![Simple factory example source sketch](assets/factory-simple-b.png)

```mermaid
classDiagram
    class Product {
        <<interface>>
        +operation()
    }
    class ConcreteProductA {
        +operation()
    }
    class ConcreteProductB {
        +operation()
    }
    class SimpleFactory {
        +createProduct(type): Product
    }

    Product <|.. ConcreteProductA
    Product <|.. ConcreteProductB
    SimpleFactory --> Product : creates
```

## Factory Method

Factory Method defines a creation operation in an abstract creator and lets subclasses decide which concrete product to create. The creator can contain business logic that works with the product abstraction.

![Factory Method source sketch](assets/factory-method.png)

![Factory Method example source sketch](assets/factory-method-example.png)

```mermaid
classDiagram
    class Product {
        <<abstract>>
        +prepare()
    }
    class ConcreteProduct {
        +prepare()
    }
    class Creator {
        <<abstract>>
        +createProduct(): Product
        +runWorkflow()
    }
    class ConcreteCreator {
        +createProduct(): Product
    }

    Product <|-- ConcreteProduct
    Creator <|-- ConcreteCreator
    Creator --> Product : creates
    ConcreteCreator ..> ConcreteProduct : returns
```

## Abstract Factory

Abstract Factory creates families of related products. The client depends on the abstract factory and abstract product interfaces, while each concrete factory supplies a compatible product family.

![Abstract factory source sketch](assets/factory-abstract.png)

```mermaid
classDiagram
    class AbstractFactory {
        <<interface>>
        +createProductA(): AbstractProductA
        +createProductB(): AbstractProductB
    }
    class ConcreteFactoryOne {
        +createProductA(): AbstractProductA
        +createProductB(): AbstractProductB
    }
    class ConcreteFactoryTwo {
        +createProductA(): AbstractProductA
        +createProductB(): AbstractProductB
    }
    class AbstractProductA {
        <<interface>>
    }
    class AbstractProductB {
        <<interface>>
    }
    class ProductAOne
    class ProductBOne
    class ProductATwo
    class ProductBTwo

    AbstractFactory <|.. ConcreteFactoryOne
    AbstractFactory <|.. ConcreteFactoryTwo
    AbstractProductA <|.. ProductAOne
    AbstractProductA <|.. ProductATwo
    AbstractProductB <|.. ProductBOne
    AbstractProductB <|.. ProductBTwo
    ConcreteFactoryOne --> ProductAOne : creates family one
    ConcreteFactoryOne --> ProductBOne : creates family one
    ConcreteFactoryTwo --> ProductATwo : creates family two
    ConcreteFactoryTwo --> ProductBTwo : creates family two
```

## Factory vs Strategy

The source note gives a useful selection rule:

- Use **Factory** when the main concern is separating creation logic from business logic.
- Use **Strategy** when the main concern is selecting between different algorithms at runtime.

They can be used together. A factory can create the strategy object that a business component will use later.

## Real-World Example

A notification system can use a Factory to create an email, SMS, or push notification object. It can then use Strategy when the delivery algorithm must change at runtime, such as selecting a retry or routing policy.

## Example

[`Examples/FactoryExample.cpp`](Examples/FactoryExample.cpp) creates email and SMS notifications through one factory.
