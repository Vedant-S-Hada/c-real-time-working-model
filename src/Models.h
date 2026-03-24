#pragma once

#include <sstream>
#include <string>

enum class IncidentType {
    Flood = 1,
    Fire = 2,
    Earthquake = 3,
    Cyclone = 4,
    Landslide = 5,
    Other = 6
};

enum class IncidentStatus {
    Reported = 1,
    InProgress = 2,
    Stabilized = 3,
    Closed = 4
};

enum class TeamSpecialization {
    Medical = 1,
    FireRescue = 2,
    Evacuation = 3,
    Engineering = 4,
    Logistics = 5
};

enum class VictimStatus {
    Waiting = 1,
    Rescued = 2,
    UnderTreatment = 3,
    Sheltered = 4,
    Discharged = 5
};

class Incident {
public:
    int id {};
    std::string title;
    IncidentType type {IncidentType::Other};
    std::string location;
    int severity {};
    IncidentStatus status {IncidentStatus::Reported};
    int assignedTeamId {-1};
    int victimsReported {};

    std::string serialize() const {
        std::ostringstream out;
        out << id << '|'
            << title << '|'
            << static_cast<int>(type) << '|'
            << location << '|'
            << severity << '|'
            << static_cast<int>(status) << '|'
            << assignedTeamId << '|'
            << victimsReported;
        return out.str();
    }

    static Incident deserialize(const std::string& line) {
        Incident incident;
        std::stringstream stream(line);
        std::string token;

        std::getline(stream, token, '|');
        incident.id = std::stoi(token);
        std::getline(stream, incident.title, '|');
        std::getline(stream, token, '|');
        incident.type = static_cast<IncidentType>(std::stoi(token));
        std::getline(stream, incident.location, '|');
        std::getline(stream, token, '|');
        incident.severity = std::stoi(token);
        std::getline(stream, token, '|');
        incident.status = static_cast<IncidentStatus>(std::stoi(token));
        std::getline(stream, token, '|');
        incident.assignedTeamId = std::stoi(token);
        std::getline(stream, token, '|');
        incident.victimsReported = std::stoi(token);
        return incident;
    }
};

class ResponseTeam {
public:
    int id {};
    std::string name;
    TeamSpecialization specialization {TeamSpecialization::Medical};
    int members {};
    bool available {true};
    std::string baseLocation;

    std::string serialize() const {
        std::ostringstream out;
        out << id << '|'
            << name << '|'
            << static_cast<int>(specialization) << '|'
            << members << '|'
            << available << '|'
            << baseLocation;
        return out.str();
    }

    static ResponseTeam deserialize(const std::string& line) {
        ResponseTeam team;
        std::stringstream stream(line);
        std::string token;

        std::getline(stream, token, '|');
        team.id = std::stoi(token);
        std::getline(stream, team.name, '|');
        std::getline(stream, token, '|');
        team.specialization = static_cast<TeamSpecialization>(std::stoi(token));
        std::getline(stream, token, '|');
        team.members = std::stoi(token);
        std::getline(stream, token, '|');
        team.available = std::stoi(token) != 0;
        std::getline(stream, team.baseLocation, '|');
        return team;
    }
};

class Shelter {
public:
    int id {};
    std::string name;
    std::string location;
    int capacity {};
    int occupied {};

    int availableCapacity() const {
        return capacity - occupied;
    }

    std::string serialize() const {
        std::ostringstream out;
        out << id << '|'
            << name << '|'
            << location << '|'
            << capacity << '|'
            << occupied;
        return out.str();
    }

    static Shelter deserialize(const std::string& line) {
        Shelter shelter;
        std::stringstream stream(line);
        std::string token;

        std::getline(stream, token, '|');
        shelter.id = std::stoi(token);
        std::getline(stream, shelter.name, '|');
        std::getline(stream, shelter.location, '|');
        std::getline(stream, token, '|');
        shelter.capacity = std::stoi(token);
        std::getline(stream, token, '|');
        shelter.occupied = std::stoi(token);
        return shelter;
    }
};

class ResourceStock {
public:
    int foodPackets {};
    int waterUnits {};
    int medicineKits {};
    int blankets {};

    std::string serialize() const {
        std::ostringstream out;
        out << foodPackets << '|'
            << waterUnits << '|'
            << medicineKits << '|'
            << blankets;
        return out.str();
    }

    static ResourceStock deserialize(const std::string& line) {
        ResourceStock stock;
        std::stringstream stream(line);
        std::string token;

        std::getline(stream, token, '|');
        stock.foodPackets = std::stoi(token);
        std::getline(stream, token, '|');
        stock.waterUnits = std::stoi(token);
        std::getline(stream, token, '|');
        stock.medicineKits = std::stoi(token);
        std::getline(stream, token, '|');
        stock.blankets = std::stoi(token);
        return stock;
    }
};

class Victim {
public:
    int id {};
    std::string name;
    int age {};
    int incidentId {-1};
    int medicalPriority {};
    VictimStatus status {VictimStatus::Waiting};
    int assignedShelterId {-1};

    std::string serialize() const {
        std::ostringstream out;
        out << id << '|'
            << name << '|'
            << age << '|'
            << incidentId << '|'
            << medicalPriority << '|'
            << static_cast<int>(status) << '|'
            << assignedShelterId;
        return out.str();
    }

    static Victim deserialize(const std::string& line) {
        Victim victim;
        std::stringstream stream(line);
        std::string token;

        std::getline(stream, token, '|');
        victim.id = std::stoi(token);
        std::getline(stream, victim.name, '|');
        std::getline(stream, token, '|');
        victim.age = std::stoi(token);
        std::getline(stream, token, '|');
        victim.incidentId = std::stoi(token);
        std::getline(stream, token, '|');
        victim.medicalPriority = std::stoi(token);
        std::getline(stream, token, '|');
        victim.status = static_cast<VictimStatus>(std::stoi(token));
        std::getline(stream, token, '|');
        victim.assignedShelterId = std::stoi(token);
        return victim;
    }
};
