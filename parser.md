```mermaid
stateDiagram-v2
    [*] --> A: 开始

    A --> B: 0~7
    A --> C: +
    A --> D: -

    B --> E: .
    B --> F: -
    B --> G: /
    B --> H: #
    B --> I: b

    C --> C: +
    C --> D: -
    C --> B: 0~7

    D --> C: +
    D --> D: -
    D --> B: 0~7

    E --> E: .
    E --> F: -
    E --> G: /

    F --> F: -
    F --> G: /
    F --> E: .

    G --> F: -
    G --> G: /
    G --> E: .

    H --> F: -
    H --> G: /
    H --> E: .

    I --> F: -
    I --> G: /
    I --> E: .
```
