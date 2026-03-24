#include "DisasterResponseSystem.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

namespace {
std::string buildPath(const std::string& directory, const std::string& filename) {
    return directory + "/" + filename;
}
}

DisasterResponseSystem::DisasterResponseSystem(std::string dataDirectory)
    : dataDirectory(std::move(dataDirectory)) {
    loadData();
    if (teams.empty() && shelters.empty() && incidents.empty() && victims.empty()) {
        seedDefaultData();
        saveData();
    }
}

void DisasterResponseSystem::run() {
    while (true) {
        printMainMenu();
        const int choice = readInt("Choose an option: ", 0, 12);

        switch (choice) {
        case 1:
            reportIncident();
            break;
        case 2:
            registerTeam();
            break;
        case 3:
            registerShelter();
            break;
        case 4:
            assignTeamToIncident();
            break;
        case 5:
            autoAssignBestTeam();
            break;
        case 6:
            registerVictim();
            break;
        case 7:
            updateVictimStatus();
            break;
        case 8:
            allocateShelterBeds();
            break;
        case 9:
            updateIncidentStatus();
            break;
        case 10:
            updateResourceInventory();
            break;
        case 11:
            generateSituationReport();
            break;
        case 12:
            listIncidents();
            listTeams();
            listShelters();
            listVictims();
            break;
        case 0:
            saveData();
            std::cout << "\nData saved. Exiting system.\n";
            return;
        default:
            break;
        }
    }
}

void DisasterResponseSystem::seedDefaultData() {
    teams.push_back({1, "Alpha Medical Unit", TeamSpecialization::Medical, 8, true, "Central Base"});
    teams.push_back({2, "Blaze Fire Squad", TeamSpecialization::FireRescue, 10, true, "North Zone"});
    teams.push_back({3, "Rapid Evac Force", TeamSpecialization::Evacuation, 12, true, "East Command"});
    teams.push_back({4, "Civic Engineering Cell", TeamSpecialization::Engineering, 6, true, "South Depot"});

    shelters.push_back({1, "Community Hall Shelter", "Ward 4", 120, 25});
    shelters.push_back({2, "Govt School Relief Camp", "Ward 7", 200, 60});
    shelters.push_back({3, "Stadium Transit Camp", "Ward 2", 350, 90});

    resources = {600, 900, 120, 300};
}

void DisasterResponseSystem::loadData() {
#ifdef _WIN32
    _mkdir(dataDirectory.c_str());
#else
    mkdir(dataDirectory.c_str(), 0777);
#endif

    std::ifstream incidentFile(buildPath(dataDirectory, "incidents.txt"));
    std::string line;
    while (std::getline(incidentFile, line)) {
        if (!line.empty()) {
            incidents.push_back(Incident::deserialize(line));
        }
    }

    std::ifstream teamFile(buildPath(dataDirectory, "teams.txt"));
    while (std::getline(teamFile, line)) {
        if (!line.empty()) {
            teams.push_back(ResponseTeam::deserialize(line));
        }
    }

    std::ifstream shelterFile(buildPath(dataDirectory, "shelters.txt"));
    while (std::getline(shelterFile, line)) {
        if (!line.empty()) {
            shelters.push_back(Shelter::deserialize(line));
        }
    }

    std::ifstream victimFile(buildPath(dataDirectory, "victims.txt"));
    while (std::getline(victimFile, line)) {
        if (!line.empty()) {
            victims.push_back(Victim::deserialize(line));
        }
    }

    std::ifstream resourceFile(buildPath(dataDirectory, "resources.txt"));
    if (std::getline(resourceFile, line) && !line.empty()) {
        resources = ResourceStock::deserialize(line);
    }
}

void DisasterResponseSystem::saveData() const {
    std::ofstream incidentFile(buildPath(dataDirectory, "incidents.txt"), std::ios::trunc);
    for (const auto& incident : incidents) {
        incidentFile << incident.serialize() << '\n';
    }

    std::ofstream teamFile(buildPath(dataDirectory, "teams.txt"), std::ios::trunc);
    for (const auto& team : teams) {
        teamFile << team.serialize() << '\n';
    }

    std::ofstream shelterFile(buildPath(dataDirectory, "shelters.txt"), std::ios::trunc);
    for (const auto& shelter : shelters) {
        shelterFile << shelter.serialize() << '\n';
    }

    std::ofstream victimFile(buildPath(dataDirectory, "victims.txt"), std::ios::trunc);
    for (const auto& victim : victims) {
        victimFile << victim.serialize() << '\n';
    }

    std::ofstream resourceFile(buildPath(dataDirectory, "resources.txt"), std::ios::trunc);
    resourceFile << resources.serialize() << '\n';
}

void DisasterResponseSystem::printMainMenu() const {
    std::cout << "\n====================================================\n";
    std::cout << "        Disaster Response Coordination System\n";
    std::cout << "====================================================\n";
    std::cout << "1. Report New Incident\n";
    std::cout << "2. Register Response Team\n";
    std::cout << "3. Register Shelter\n";
    std::cout << "4. Manually Assign Team to Incident\n";
    std::cout << "5. Auto Assign Best Team\n";
    std::cout << "6. Register Victim\n";
    std::cout << "7. Update Victim Rescue Status\n";
    std::cout << "8. Allocate Shelter Beds\n";
    std::cout << "9. Update Incident Status\n";
    std::cout << "10. Update Resource Inventory\n";
    std::cout << "11. Generate Situation Report\n";
    std::cout << "12. View All Records\n";
    std::cout << "0. Save and Exit\n";
    std::cout << "====================================================\n";
}

void DisasterResponseSystem::reportIncident() {
    Incident incident;
    incident.id = nextIncidentId();
    incident.title = readLine("Incident title: ");
    incident.type = static_cast<IncidentType>(readInt("Type (1 Flood, 2 Fire, 3 Earthquake, 4 Cyclone, 5 Landslide, 6 Other): ", 1, 6));
    incident.location = readLine("Location: ");
    incident.severity = readInt("Severity (1-10): ", 1, 10);
    incident.victimsReported = readInt("Victims reported: ", 0, 100000);
    incidents.push_back(incident);
    saveData();

    std::cout << "\nIncident #" << incident.id << " recorded successfully.\n";
    std::cout << "Recommended response specialization: " << specializationToString(preferredSpecialization(incident.type)) << '\n';
}

void DisasterResponseSystem::registerTeam() {
    ResponseTeam team;
    team.id = nextTeamId();
    team.name = readLine("Team name: ");
    team.specialization = static_cast<TeamSpecialization>(readInt("Specialization (1 Medical, 2 FireRescue, 3 Evacuation, 4 Engineering, 5 Logistics): ", 1, 5));
    team.members = readInt("Number of members: ", 1, 1000);
    team.baseLocation = readLine("Base location: ");
    teams.push_back(team);
    saveData();

    std::cout << "\nTeam #" << team.id << " registered successfully.\n";
}

void DisasterResponseSystem::registerShelter() {
    Shelter shelter;
    shelter.id = nextShelterId();
    shelter.name = readLine("Shelter name: ");
    shelter.location = readLine("Shelter location: ");
    shelter.capacity = readInt("Capacity: ", 1, 100000);
    shelter.occupied = readInt("Current occupants: ", 0, shelter.capacity);
    shelters.push_back(shelter);
    saveData();

    std::cout << "\nShelter #" << shelter.id << " registered successfully.\n";
}

void DisasterResponseSystem::assignTeamToIncident() {
    if (incidents.empty() || teams.empty()) {
        std::cout << "\nAt least one incident and one team are required.\n";
        return;
    }

    listIncidents();
    const int incidentId = readInt("Enter incident ID: ", 1, 1000000);
    Incident* incident = findIncidentById(incidentId);
    if (incident == nullptr) {
        std::cout << "\nIncident not found.\n";
        return;
    }

    listTeams();
    const int teamId = readInt("Enter team ID: ", 1, 1000000);
    ResponseTeam* team = findTeamById(teamId);
    if (team == nullptr) {
        std::cout << "\nTeam not found.\n";
        return;
    }

    if (!team->available) {
        std::cout << "\nThis team is already deployed.\n";
        return;
    }

    incident->assignedTeamId = teamId;
    incident->status = IncidentStatus::InProgress;
    team->available = false;
    saveData();

    std::cout << "\nTeam assigned to incident successfully.\n";
}

void DisasterResponseSystem::autoAssignBestTeam() {
    if (incidents.empty() || teams.empty()) {
        std::cout << "\nAt least one incident and one team are required.\n";
        return;
    }

    listIncidents();
    const int incidentId = readInt("Enter incident ID for auto assignment: ", 1, 1000000);
    Incident* incident = findIncidentById(incidentId);
    if (incident == nullptr) {
        std::cout << "\nIncident not found.\n";
        return;
    }

    ResponseTeam* bestTeam = nullptr;
    int bestScore = -1;

    for (auto& team : teams) {
        if (!team.available) {
            continue;
        }

        const int score = dispatchScore(*incident, team);
        if (score > bestScore) {
            bestScore = score;
            bestTeam = &team;
        }
    }

    if (bestTeam == nullptr) {
        std::cout << "\nNo available team could be dispatched.\n";
        return;
    }

    incident->assignedTeamId = bestTeam->id;
    incident->status = IncidentStatus::InProgress;
    bestTeam->available = false;
    saveData();

    std::cout << "\nAuto dispatch selected Team #" << bestTeam->id
              << " (" << bestTeam->name << ") with score " << bestScore << ".\n";
}

void DisasterResponseSystem::registerVictim() {
    if (incidents.empty()) {
        std::cout << "\nCreate an incident before adding victims.\n";
        return;
    }

    Victim victim;
    victim.id = nextVictimId();
    victim.name = readLine("Victim name: ");
    victim.age = readInt("Victim age: ", 0, 120);
    listIncidents();
    victim.incidentId = readInt("Incident ID linked to victim: ", 1, 1000000);
    if (findIncidentById(victim.incidentId) == nullptr) {
        std::cout << "\nIncident not found.\n";
        return;
    }

    victim.medicalPriority = readInt("Medical priority (1 low - 5 critical): ", 1, 5);
    victims.push_back(victim);
    saveData();

    std::cout << "\nVictim #" << victim.id << " registered successfully.\n";
}

void DisasterResponseSystem::updateVictimStatus() {
    if (victims.empty()) {
        std::cout << "\nNo victims registered.\n";
        return;
    }

    listVictims();
    const int victimId = readInt("Enter victim ID to update: ", 1, 1000000);
    Victim* victim = findVictimById(victimId);
    if (victim == nullptr) {
        std::cout << "\nVictim not found.\n";
        return;
    }

    victim->status = static_cast<VictimStatus>(readInt("New status (1 Waiting, 2 Rescued, 3 UnderTreatment, 4 Sheltered, 5 Discharged): ", 1, 5));

    if (victim->status == VictimStatus::Sheltered) {
        listShelters();
        const int shelterId = readInt("Assign shelter ID: ", 1, 1000000);
        Shelter* shelter = findShelterById(shelterId);
        if (shelter == nullptr) {
            std::cout << "\nShelter not found.\n";
            return;
        }
        if (shelter->availableCapacity() < 1) {
            std::cout << "\nSelected shelter is full.\n";
            return;
        }
        if (victim->assignedShelterId == -1) {
            ++shelter->occupied;
        }
        victim->assignedShelterId = shelterId;
    }

    if (victim->status == VictimStatus::Discharged && victim->assignedShelterId != -1) {
        Shelter* shelter = findShelterById(victim->assignedShelterId);
        if (shelter != nullptr && shelter->occupied > 0) {
            --shelter->occupied;
        }
        victim->assignedShelterId = -1;
    }

    saveData();
    std::cout << "\nVictim status updated.\n";
}

void DisasterResponseSystem::allocateShelterBeds() {
    if (shelters.empty()) {
        std::cout << "\nNo shelters available.\n";
        return;
    }

    listShelters();
    const int shelterId = readInt("Enter shelter ID: ", 1, 1000000);
    Shelter* shelter = findShelterById(shelterId);
    if (shelter == nullptr) {
        std::cout << "\nShelter not found.\n";
        return;
    }

    const int people = readInt("Number of people to allocate: ", 1, 100000);
    if (people > shelter->availableCapacity()) {
        std::cout << "\nAllocation failed. Not enough capacity.\n";
        return;
    }

    shelter->occupied += people;
    saveData();
    std::cout << "\nShelter allocation completed.\n";
}

void DisasterResponseSystem::updateIncidentStatus() {
    if (incidents.empty()) {
        std::cout << "\nNo incidents available.\n";
        return;
    }

    listIncidents();
    const int incidentId = readInt("Enter incident ID to update: ", 1, 1000000);
    Incident* incident = findIncidentById(incidentId);
    if (incident == nullptr) {
        std::cout << "\nIncident not found.\n";
        return;
    }

    incident->status = static_cast<IncidentStatus>(readInt("New status (1 Reported, 2 InProgress, 3 Stabilized, 4 Closed): ", 1, 4));
    if (incident->status == IncidentStatus::Closed && incident->assignedTeamId != -1) {
        ResponseTeam* team = findTeamById(incident->assignedTeamId);
        if (team != nullptr) {
            team->available = true;
        }
    }

    saveData();
    std::cout << "\nIncident status updated.\n";
}

void DisasterResponseSystem::updateResourceInventory() {
    std::cout << "\nCurrent Resources\n";
    std::cout << "Food Packets : " << resources.foodPackets << '\n';
    std::cout << "Water Units  : " << resources.waterUnits << '\n';
    std::cout << "Medicine Kits: " << resources.medicineKits << '\n';
    std::cout << "Blankets     : " << resources.blankets << '\n';

    resources.foodPackets = readInt("New food packet count: ", 0, 1000000);
    resources.waterUnits = readInt("New water unit count: ", 0, 1000000);
    resources.medicineKits = readInt("New medicine kit count: ", 0, 1000000);
    resources.blankets = readInt("New blanket count: ", 0, 1000000);
    saveData();

    std::cout << "\nResource inventory updated.\n";
}

void DisasterResponseSystem::generateSituationReport() const {
    int openIncidents = 0;
    int criticalIncidents = 0;
    int deployedTeams = 0;
    int availableBeds = 0;
    int criticalVictims = 0;
    int shelteredVictims = 0;

    for (const auto& incident : incidents) {
        if (incident.status != IncidentStatus::Closed) {
            ++openIncidents;
        }
        if (incident.severity >= 8 && incident.status != IncidentStatus::Closed) {
            ++criticalIncidents;
        }
    }

    for (const auto& team : teams) {
        if (!team.available) {
            ++deployedTeams;
        }
    }

    for (const auto& shelter : shelters) {
        availableBeds += shelter.availableCapacity();
    }

    for (const auto& victim : victims) {
        if (victim.medicalPriority >= 4 && victim.status != VictimStatus::Discharged) {
            ++criticalVictims;
        }
        if (victim.status == VictimStatus::Sheltered) {
            ++shelteredVictims;
        }
    }

    std::cout << "\n========== Situation Report ==========\n";
    std::cout << "Total incidents         : " << incidents.size() << '\n';
    std::cout << "Open incidents          : " << openIncidents << '\n';
    std::cout << "Critical incidents      : " << criticalIncidents << '\n';
    std::cout << "Registered teams        : " << teams.size() << '\n';
    std::cout << "Currently deployed      : " << deployedTeams << '\n';
    std::cout << "Registered shelters     : " << shelters.size() << '\n';
    std::cout << "Total beds available    : " << availableBeds << '\n';
    std::cout << "Tracked victims         : " << victims.size() << '\n';
    std::cout << "High-priority victims   : " << criticalVictims << '\n';
    std::cout << "Sheltered victims       : " << shelteredVictims << '\n';
    std::cout << "Food packets in stock   : " << resources.foodPackets << '\n';
    std::cout << "Water units in stock    : " << resources.waterUnits << '\n';
    std::cout << "Medicine kits in stock  : " << resources.medicineKits << '\n';
    std::cout << "Blankets in stock       : " << resources.blankets << '\n';
    std::cout << "======================================\n";
}

void DisasterResponseSystem::listIncidents() const {
    std::cout << "\nIncidents\n";
    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(24) << "Title"
              << std::setw(14) << "Type"
              << std::setw(16) << "Location"
              << std::setw(10) << "Severity"
              << std::setw(14) << "Status"
              << "Team\n";

    for (const auto& incident : incidents) {
        std::cout << std::setw(5) << incident.id
                  << std::setw(24) << incident.title.substr(0, 22)
                  << std::setw(14) << incidentTypeToString(incident.type)
                  << std::setw(16) << incident.location.substr(0, 14)
                  << std::setw(10) << incident.severity
                  << std::setw(14) << incidentStatusToString(incident.status)
                  << (incident.assignedTeamId == -1 ? "None" : std::to_string(incident.assignedTeamId))
                  << '\n';
    }

    if (incidents.empty()) {
        std::cout << "No incidents recorded.\n";
    }
}

void DisasterResponseSystem::listTeams() const {
    std::cout << "\nResponse Teams\n";
    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(24) << "Name"
              << std::setw(16) << "Specialization"
              << std::setw(10) << "Members"
              << std::setw(12) << "Available"
              << "Base\n";

    for (const auto& team : teams) {
        std::cout << std::setw(5) << team.id
                  << std::setw(24) << team.name.substr(0, 22)
                  << std::setw(16) << specializationToString(team.specialization)
                  << std::setw(10) << team.members
                  << std::setw(12) << (team.available ? "Yes" : "No")
                  << team.baseLocation
                  << '\n';
    }

    if (teams.empty()) {
        std::cout << "No teams registered.\n";
    }
}

void DisasterResponseSystem::listShelters() const {
    std::cout << "\nShelters\n";
    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(28) << "Name"
              << std::setw(18) << "Location"
              << std::setw(10) << "Capacity"
              << std::setw(10) << "Filled"
              << "Free\n";

    for (const auto& shelter : shelters) {
        std::cout << std::setw(5) << shelter.id
                  << std::setw(28) << shelter.name.substr(0, 26)
                  << std::setw(18) << shelter.location.substr(0, 16)
                  << std::setw(10) << shelter.capacity
                  << std::setw(10) << shelter.occupied
                  << shelter.availableCapacity()
                  << '\n';
    }

    if (shelters.empty()) {
        std::cout << "No shelters registered.\n";
    }
}

void DisasterResponseSystem::listVictims() const {
    std::cout << "\nVictims\n";
    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(20) << "Name"
              << std::setw(6) << "Age"
              << std::setw(10) << "Incident"
              << std::setw(10) << "Priority"
              << std::setw(18) << "Status"
              << "Shelter\n";

    for (const auto& victim : victims) {
        std::cout << std::setw(5) << victim.id
                  << std::setw(20) << victim.name.substr(0, 18)
                  << std::setw(6) << victim.age
                  << std::setw(10) << victim.incidentId
                  << std::setw(10) << victim.medicalPriority
                  << std::setw(18) << victimStatusToString(victim.status)
                  << (victim.assignedShelterId == -1 ? "None" : std::to_string(victim.assignedShelterId))
                  << '\n';
    }

    if (victims.empty()) {
        std::cout << "No victims registered.\n";
    }
}

Incident* DisasterResponseSystem::findIncidentById(int id) {
    for (auto& incident : incidents) {
        if (incident.id == id) {
            return &incident;
        }
    }
    return nullptr;
}

ResponseTeam* DisasterResponseSystem::findTeamById(int id) {
    for (auto& team : teams) {
        if (team.id == id) {
            return &team;
        }
    }
    return nullptr;
}

Shelter* DisasterResponseSystem::findShelterById(int id) {
    for (auto& shelter : shelters) {
        if (shelter.id == id) {
            return &shelter;
        }
    }
    return nullptr;
}

Victim* DisasterResponseSystem::findVictimById(int id) {
    for (auto& victim : victims) {
        if (victim.id == id) {
            return &victim;
        }
    }
    return nullptr;
}

int DisasterResponseSystem::nextIncidentId() const {
    int maxId = 0;
    for (const auto& incident : incidents) {
        if (incident.id > maxId) {
            maxId = incident.id;
        }
    }
    return maxId + 1;
}

int DisasterResponseSystem::nextTeamId() const {
    int maxId = 0;
    for (const auto& team : teams) {
        if (team.id > maxId) {
            maxId = team.id;
        }
    }
    return maxId + 1;
}

int DisasterResponseSystem::nextShelterId() const {
    int maxId = 0;
    for (const auto& shelter : shelters) {
        if (shelter.id > maxId) {
            maxId = shelter.id;
        }
    }
    return maxId + 1;
}

int DisasterResponseSystem::nextVictimId() const {
    int maxId = 0;
    for (const auto& victim : victims) {
        if (victim.id > maxId) {
            maxId = victim.id;
        }
    }
    return maxId + 1;
}

int DisasterResponseSystem::dispatchScore(const Incident& incident, const ResponseTeam& team) const {
    int score = 0;
    const TeamSpecialization preferred = preferredSpecialization(incident.type);

    if (team.specialization == preferred) {
        score += 60;
    }
    if (team.baseLocation.find(incident.location) != std::string::npos ||
        incident.location.find(team.baseLocation) != std::string::npos) {
        score += 15;
    }

    score += team.members * 2;
    score += incident.severity * 3;

    if (incident.victimsReported > 50 && team.specialization == TeamSpecialization::Medical) {
        score += 20;
    }
    if (incident.severity >= 8 && team.specialization == TeamSpecialization::Evacuation) {
        score += 10;
    }

    return score;
}

TeamSpecialization DisasterResponseSystem::preferredSpecialization(IncidentType type) const {
    switch (type) {
    case IncidentType::Flood:
    case IncidentType::Cyclone:
        return TeamSpecialization::Evacuation;
    case IncidentType::Fire:
        return TeamSpecialization::FireRescue;
    case IncidentType::Earthquake:
    case IncidentType::Landslide:
        return TeamSpecialization::Engineering;
    case IncidentType::Other:
    default:
        return TeamSpecialization::Logistics;
    }
}

std::string DisasterResponseSystem::incidentTypeToString(IncidentType type) {
    switch (type) {
    case IncidentType::Flood:
        return "Flood";
    case IncidentType::Fire:
        return "Fire";
    case IncidentType::Earthquake:
        return "Earthquake";
    case IncidentType::Cyclone:
        return "Cyclone";
    case IncidentType::Landslide:
        return "Landslide";
    case IncidentType::Other:
    default:
        return "Other";
    }
}

std::string DisasterResponseSystem::incidentStatusToString(IncidentStatus status) {
    switch (status) {
    case IncidentStatus::Reported:
        return "Reported";
    case IncidentStatus::InProgress:
        return "InProgress";
    case IncidentStatus::Stabilized:
        return "Stabilized";
    case IncidentStatus::Closed:
        return "Closed";
    default:
        return "Unknown";
    }
}

std::string DisasterResponseSystem::specializationToString(TeamSpecialization specialization) {
    switch (specialization) {
    case TeamSpecialization::Medical:
        return "Medical";
    case TeamSpecialization::FireRescue:
        return "FireRescue";
    case TeamSpecialization::Evacuation:
        return "Evacuation";
    case TeamSpecialization::Engineering:
        return "Engineering";
    case TeamSpecialization::Logistics:
        return "Logistics";
    default:
        return "Unknown";
    }
}

std::string DisasterResponseSystem::victimStatusToString(VictimStatus status) {
    switch (status) {
    case VictimStatus::Waiting:
        return "Waiting";
    case VictimStatus::Rescued:
        return "Rescued";
    case VictimStatus::UnderTreatment:
        return "UnderTreatment";
    case VictimStatus::Sheltered:
        return "Sheltered";
    case VictimStatus::Discharged:
        return "Discharged";
    default:
        return "Unknown";
    }
}

int DisasterResponseSystem::readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::cout << prompt;
        int value;
        if (std::cin >> value && value >= minValue && value <= maxValue) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cout << "Invalid input. Please try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string DisasterResponseSystem::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}
