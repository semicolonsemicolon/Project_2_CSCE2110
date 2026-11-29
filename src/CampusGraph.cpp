#include "../include/CampusGraph.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <queue>

using namespace std;

Building::Building(const std::string& buildingName) : name(buildingName) {}

std::string Building::GetName() const { return name; }

const std::vector<Building*>& Building::GetAdjacent() const { return adjacent; }

void Building::AddAdjacent(Building* building) { adjacent.push_back(building); }

CampusGraph::CampusGraph() : connectionCount(0) {}

CampusGraph::~CampusGraph() {
    for (Building* building : buildings) delete building;
}

std::string CampusGraph::trim(const std::string& value) {
    std::string::size_type first = 0;
    while (first < value.size() &&
           std::isspace(static_cast<unsigned char>(value[first]))) ++first;
    std::string::size_type last = value.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(value[last - 1]))) --last;
    return value.substr(first, last - first);
}

std::string CampusGraph::lower(const std::string& value) {
    std::string result = value;
    for (char& character : result) {
        character = static_cast<char>(std::tolower(
            static_cast<unsigned char>(character)));
    }
    return result;
}

void CampusGraph::loadFromFiles(const std::string& dataPath) {
    std::string buildingsFile = dataPath + "/buildings.txt";
    std::ifstream input(buildingsFile.c_str());
    std::size_t accepted = 0;
    std::size_t rejected = 0;
    if (!input.is_open()) {
        std::cout << "Error: unable to open " << buildingsFile << "." << std::endl;
        std::cout << "Load summary: " << buildingsFile
                  << ": 0 accepted, 0 rejected" << std::endl;
    } else {
        std::string line;
        std::size_t lineNumber = 0;
        while (std::getline(input, line)) {
            ++lineNumber;
            std::string name = trim(line);
            if (name.empty() || name[0] == '#') continue;
            if (GetBuildingByName(name) != nullptr) {
                ++rejected;
                std::cout << "Warning: " << buildingsFile << " line "
                          << lineNumber << ": duplicate building name." << std::endl;
            } else {
                buildings.push_back(new Building(name));
                ++accepted;
            }
        }
        input.close();
        std::cout << "Load summary: " << buildingsFile << ": " << accepted
                  << " accepted, " << rejected << " rejected" << std::endl;
    }

    std::string connectionsFile = dataPath + "/connections.txt";
    input.open(connectionsFile.c_str());
    accepted = 0;
    rejected = 0;
    if (!input.is_open()) {
        std::cout << "Error: unable to open " << connectionsFile << "." << std::endl;
        std::cout << "Load summary: " << connectionsFile
                  << ": 0 accepted, 0 rejected" << std::endl;
    } else {
        std::string line;
        std::size_t lineNumber = 0;
        while (std::getline(input, line)) {
            ++lineNumber;
            std::string record = trim(line);
            if (record.empty() || record[0] == '#') continue;
            std::string::size_type separator = record.find('|');
            bool validFormat = separator != std::string::npos &&
                record.find('|', separator + 1) == std::string::npos;
            if (!validFormat) {
                ++rejected;
                std::cout << "Warning: " << connectionsFile << " line "
                          << lineNumber << ": malformed connection record." << std::endl;
                continue;
            }
            std::string first = record.substr(0, separator);
            std::string second = record.substr(separator + 1);
            first = trim(first);
            second = trim(second);
            Building* buildingA = GetBuildingByName(first);
            Building* buildingB = GetBuildingByName(second);
            if (buildingA == nullptr || buildingB == nullptr) {
                ++rejected;
                std::cout << "Warning: " << connectionsFile << " line "
                          << lineNumber << ": unknown building reference." << std::endl;
            } else if (buildingA == buildingB) {
                ++rejected;
                std::cout << "Warning: " << connectionsFile << " line "
                          << lineNumber << ": self connection." << std::endl;
            } else {
                bool duplicate = false;
                for (Building* neighbor : buildingA->GetAdjacent()) {
                    if (neighbor == buildingB) duplicate = true;
                }
                if (duplicate) {
                    ++rejected;
                    std::cout << "Warning: " << connectionsFile << " line "
                              << lineNumber << ": duplicate connection." << std::endl;
                } else {
                    buildingA->AddAdjacent(buildingB);
                    buildingB->AddAdjacent(buildingA);
                    ++connectionCount;
                    ++accepted;
                }
            }
        }
        input.close();
        std::cout << "Load summary: " << connectionsFile << ": " << accepted
                  << " accepted, " << rejected << " rejected" << std::endl;
    }
}

std::vector<std::string> CampusGraph::getBuildingNames() const {
    std::vector<std::string> names;
    for (Building* building : buildings) names.push_back(building->GetName());
    return names;
}

Building* CampusGraph::GetBuildingByName(const std::string& name) {
    std::string target = lower(trim(name));
    for (Building* building : buildings) {
        if (lower(building->GetName()) == target) return building;
    }
    return nullptr;
}

const std::vector<Building*>& CampusGraph::getBuildings() const { return buildings; }

std::size_t CampusGraph::getConnectionCount() const { return connectionCount; }

void CampusGraph::DisplayAdjacencyList() const {
    std::cout << "Adjacency list:" << std::endl;
    for (Building* building : buildings) {
        std::cout << building->GetName() << ":";
        const std::vector<Building*>& neighbors = building->GetAdjacent();
        if (neighbors.empty()) {
            std::cout << " (no connections)";
        } else {
            for (std::size_t i = 0; i < neighbors.size(); ++i) {
                std::cout << (i == 0 ? " " : ", ")
                          << neighbors[i]->GetName();
            }
        }
        std::cout << std::endl;
    }
}

void CampusGraph::ViewGraphStats() const {
    std::cout << "Total buildings: " << buildings.size() << std::endl;
    std::cout << "Total connections: " << connectionCount << std::endl;
    for (Building* building : buildings) {
        std::cout << building->GetName() << ": degree "
                  << building->GetAdjacent().size() << std::endl;
    }
}

void CampusGraph::GetReachableBuildings(Building* start) const {
    if (start == nullptr) return;

    std::queue<Building*> pending;
    std::vector<Building*> bfsOrder;
    std::vector<int> distances(buildings.size(), -1);
    std::vector<bool> visited(buildings.size(), false);

    std::size_t startIndex = 0;
    for (std::size_t i = 0; i < buildings.size(); ++i) {
        if (buildings[i] == start) {
            startIndex = i;
            break;
        }
    }

    pending.push(start);
    visited[startIndex] = true;
    distances[startIndex] = 0;

    while (!pending.empty()) {
        Building* current = pending.front();
        pending.pop();

        std::size_t currentIndex = 0;
        for (std::size_t i = 0; i < buildings.size(); ++i) {
            if (buildings[i] == current) {
                currentIndex = i;
                break;
            }
        }
        bfsOrder.push_back(current);

        for (Building* neighbor : current->GetAdjacent()) {
            for (std::size_t i = 0; i < buildings.size(); ++i) {
                if (buildings[i] == neighbor && !visited[i]) {
                    visited[i] = true;
                    distances[i] = distances[currentIndex] + 1;
                    pending.push(neighbor);
                }
            }
        }
    }

    std::cout << "Reachable from " << start->GetName() << ":" << std::endl;
    for (Building* building : bfsOrder) {
        for (std::size_t i = 0; i < buildings.size(); ++i) {
            if (buildings[i] == building) {
                std::cout << building->GetName() << " (distance "
                          << distances[i] << ")" << std::endl;
                break;
            }
        }
    }
    std::cout << "Reachable: " << bfsOrder.size() << " of "
              << buildings.size() << " buildings" << std::endl;
}
