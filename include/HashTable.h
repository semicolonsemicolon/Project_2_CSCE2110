#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include "FacilityRecords.h"

class HashTable {
private:
    struct HashNode {
        std::string key;
        Facility facility;
        HashNode* next;
    };

    std::vector<HashNode*> table;
    std::vector<Facility> insertionOrder;
    std::size_t entries;
    static std::size_t hashFunction(const std::string& key);
    static std::size_t nextPrime(std::size_t value);
    void rehash(std::size_t newCapacity);

public:
    explicit HashTable(std::size_t initialCapacity = 31);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(const Facility& facility);
    bool search(const std::string& id, Facility& result) const;
    void displayAll() const;
    void loadFromFile(const std::string& filename, const std::vector<std::string>& buildingNames);
    std::size_t getCapacity() const;
    std::size_t getEntries() const;
}; 

#endif
