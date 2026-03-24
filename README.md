# Disaster Response Coordination System

A working `C++` OODP project that simulates real-time disaster management operations with smart team dispatch, victim rescue tracking, shelter coordination, and persistent storage.

## Why This Project Stands Out

This is not a basic record-management app. It models an actual emergency coordination workflow:

- incidents are reported with severity and victim counts
- the system recommends and auto-assigns the best response team
- victims are tracked through rescue, treatment, shelter, and discharge
- shelters maintain live occupancy
- resources are monitored for response readiness
- all data is persisted in files for repeat demos

## Core Features

- Incident reporting with type, location, severity, and victims reported
- Manual team assignment and smart auto-dispatch based on incident profile
- Response team registration with specialization and availability
- Victim registration with medical priority and rescue status
- Shelter registration and live bed allocation
- Resource inventory management
- Situation report generation for command overview
- File-based persistence across runs

## OODP Concepts Used

- Classes and objects
- Encapsulation
- Enum-based state modeling
- Composition
- Modular design with separate headers and source files
- STL containers
- File handling and serialization

## Project Structure

```text
src/
  main.cpp
  Models.h
  DisasterResponseSystem.h
  DisasterResponseSystem.cpp
data/
  incidents.txt
  teams.txt
  shelters.txt
  victims.txt
  resources.txt
```

## Main Modules

1. `Incident Management`
Records disaster type, severity, location, assigned team, and operational status.

2. `Smart Dispatch Engine`
Calculates a dispatch score based on incident type, severity, team specialization, team size, and location similarity.

3. `Victim Rescue Tracking`
Tracks each victim from waiting state to rescued, under treatment, sheltered, and discharged.

4. `Shelter Coordination`
Maintains shelter capacity, occupancy, and victim placement.

5. `Resource Monitoring`
Stores current availability of food, water, medicine kits, and blankets.

6. `Situation Reporting`
Generates high-level command summaries for incidents, teams, shelters, victims, and resources.

## Class Diagram

```mermaid
classDiagram
    class DisasterResponseSystem {
        -string dataDirectory
        -vector~Incident~ incidents
        -vector~ResponseTeam~ teams
        -vector~Shelter~ shelters
        -vector~Victim~ victims
        -ResourceStock resources
        +run()
        -reportIncident()
        -assignTeamToIncident()
        -autoAssignBestTeam()
        -registerVictim()
        -updateVictimStatus()
        -allocateShelterBeds()
        -generateSituationReport()
        -dispatchScore(Incident, ResponseTeam) int
    }

    class Incident {
        +int id
        +string title
        +IncidentType type
        +string location
        +int severity
        +IncidentStatus status
        +int assignedTeamId
        +int victimsReported
        +serialize() string
        +deserialize(string) Incident
    }

    class ResponseTeam {
        +int id
        +string name
        +TeamSpecialization specialization
        +int members
        +bool available
        +string baseLocation
        +serialize() string
        +deserialize(string) ResponseTeam
    }

    class Victim {
        +int id
        +string name
        +int age
        +int incidentId
        +int medicalPriority
        +VictimStatus status
        +int assignedShelterId
        +serialize() string
        +deserialize(string) Victim
    }

    class Shelter {
        +int id
        +string name
        +string location
        +int capacity
        +int occupied
        +availableCapacity() int
        +serialize() string
        +deserialize(string) Shelter
    }

    class ResourceStock {
        +int foodPackets
        +int waterUnits
        +int medicineKits
        +int blankets
        +serialize() string
        +deserialize(string) ResourceStock
    }

    DisasterResponseSystem "1" *-- "*" Incident
    DisasterResponseSystem "1" *-- "*" ResponseTeam
    DisasterResponseSystem "1" *-- "*" Shelter
    DisasterResponseSystem "1" *-- "*" Victim
    DisasterResponseSystem "1" *-- "1" ResourceStock
    Incident --> ResponseTeam : assignedTeamId
    Victim --> Incident : incidentId
    Victim --> Shelter : assignedShelterId
```

## Suggested Viva Explanation

You can describe the project like this:

`The Disaster Response Coordination System is a real-time emergency management simulator developed in C++. It uses object-oriented design to manage incidents, response teams, shelters, victims, and resource inventory. A smart dispatch module automatically selects the most suitable team based on specialization and severity. Victims are tracked through rescue stages, and shelter occupancy is updated dynamically.`

## Compile

Using `g++`:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/DisasterResponseSystem.cpp -o disaster_response
```

## Run

```bash
./disaster_response
```

On first launch, the program seeds default teams, shelters, and resources so the project can be demonstrated immediately.
