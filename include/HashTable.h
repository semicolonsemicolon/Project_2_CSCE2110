#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <list>
#include <vector>
#include <string>
#include "FacilityRecords.h"

using namespace std;

class CampusGraph;

class HashTable {
private:
    struct HashNode {
      string key;
      int facilityIndex;
    };

    vector<list<HashNode> > table;
    vector<Facility> facilities;
    int capacity;
    int entries;
    int collisions;

    int hashFunction(const string& key) const;

public:
    HashTable();

    bool Insert(const Facility& facility);
    bool Search(const string& id, Facility& facility) const;
    void LoadFromFile(const string& filename);
    void LoadFromFile(const string& filename, CampusGraph& campusGraph);
    void DisplayAll() const;
    void SearchByName(const string& name) const;
    void SearchByCategory(const string& category) const;
    void CategoryReport() const;
    void DisplayDiagnostics() const;

    int getCapacity() const;
    int getEntries() const;
    int getCollisions() const;
    const vector<Facility>& GetFacilities() const;
};

#endif
