#pragma once

#include "Models.h"

#include <string>
#include <vector>

class DisasterResponseSystem {
public:
    explicit DisasterResponseSystem(std::string dataDirectory = "data");
    void run();

private:
    std::string dataDirectory;
    std::vector<Incident> incidents;
    std::vector<ResponseTeam> teams;
    std::vector<Shelter> shelters;
    std::vector<Victim> victims;
    ResourceStock resources;

    void seedDefaultData();
    void loadData();
    void saveData() const;

    void printMainMenu() const;
    void reportIncident();
    void registerTeam();
    void registerShelter();
    void assignTeamToIncident();
    void autoAssignBestTeam();
    void registerVictim();
    void updateVictimStatus();
    void allocateShelterBeds();
    void updateIncidentStatus();
    void updateResourceInventory();
    void generateSituationReport() const;
    void listIncidents() const;
    void listTeams() const;
    void listShelters() const;
    void listVictims() const;

    Incident* findIncidentById(int id);
    ResponseTeam* findTeamById(int id);
    Shelter* findShelterById(int id);
    Victim* findVictimById(int id);

    int nextIncidentId() const;
    int nextTeamId() const;
    int nextShelterId() const;
    int nextVictimId() const;
    int dispatchScore(const Incident& incident, const ResponseTeam& team) const;
    TeamSpecialization preferredSpecialization(IncidentType type) const;

    static std::string incidentTypeToString(IncidentType type);
    static std::string incidentStatusToString(IncidentStatus status);
    static std::string specializationToString(TeamSpecialization specialization);
    static std::string victimStatusToString(VictimStatus status);
    static int readInt(const std::string& prompt, int minValue, int maxValue);
    static std::string readLine(const std::string& prompt);
};
