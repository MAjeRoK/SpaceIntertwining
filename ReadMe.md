# Space Intertwining

Space Intertwining is a project about two space astronauts that have to help each other.

One spaceman is Russian, another is Chinese. They have to help eachother in order to rescue themselves.

## An example of a story:

```mermaid
flowchart TB
    subgraph Cosmos [One Cosmos]
        direction TB
        
        subgraph Story1 [Story 1: Russian Astronaut]
            R1[Problem A] --> R2[Action]
            R2 --> R3[Needs Help]
        end
        
        subgraph Story2 [Story 2: Chinese Astronaut]
            C1[Problem B] --> C2[Action]
            C2 --> C3[Needs Help]
        end
        
        R3 <-->|Mutual Support| C3
        R3 <-->|Mutual Support| C1
        C3 <-->|Mutual Support| R1
        
        R3 --> Rescue[Rescue Together]
        C3 --> Rescue
    end
    
    style Rescue fill:#4CAF50,color:#fff
    style Cosmos fill:#d3d3d3,color:#fff,stroke:#16213e
    style Story1 fill:#add8e6,color:#fff
    style Story2 fill:#c0504d,color:#fff
```

Мы настроили Perforce и приехали на Марафон 12:00 MSK