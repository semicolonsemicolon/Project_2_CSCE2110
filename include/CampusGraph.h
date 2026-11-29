#ifndef CAMPUS_GRAPH_H
#define CAMPUS_GRAPH_H

#include <string>
#include <vector>

class Building {
private:
    std::string name;
    std::vector<Building*> adjacent;
public:
    explicit Building(const std::string& name);
    std::string GetName() const;
    const std::vector<Building*>& GetAdjacent() const;
    void AddAdjacent(Building* building);
};

class CampusGraph {
private:
    std::vector<Building*> buildings;
    std::size_t connectionCount;
    static std::string trim(const std::string& value);
    static std::string lower(const std::string& value);
public:
    CampusGraph();
    ~CampusGraph();
    CampusGraph(const CampusGraph&) = delete;
    CampusGraph& operator=(const CampusGraph&) = delete;

    void loadFromFiles(const std::string& dataPath);
    std::vector<std::string> getBuildingNames() const;
    Building* GetBuildingByName(const std::string& name);
    const std::vector<Building*>& getBuildings() const;
    std::size_t getConnectionCount() const;
    void DisplayAdjacencyList() const;
    void ViewGraphStats() const;
    void GetReachableBuildings(Building* start) const;
};

#endif