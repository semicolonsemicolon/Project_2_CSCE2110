#include "../include/HashTable.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
std::string trim(const std::string& value) {
    std::string::size_type first = 0;
    while (first < value.size() &&
           std::isspace(static_cast<unsigned char>(value[first]))) ++first;
    std::string::size_type last = value.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(value[last - 1]))) --last;
    return value.substr(first, last - first);
}

std::string lower(const std::string& value) {
    std::string result = value;
    for (char& character : result) {
        character = static_cast<char>(std::tolower(
            static_cast<unsigned char>(character)));
    }
    return result;
}

bool isPrime(std::size_t value) {
    if (value < 2) return false;
    if (value % 2 == 0) return value == 2;
    for (std::size_t divisor = 3; divisor * divisor <= value; divisor += 2) {
        if (value % divisor == 0) return false;
    }
    return true;
}

bool validFacilityId(const std::string& id) {
    if (id.size() != 4 || id[0] != 'F') return false;
    return std::isdigit(static_cast<unsigned char>(id[1])) &&
           std::isdigit(static_cast<unsigned char>(id[2])) &&
           std::isdigit(static_cast<unsigned char>(id[3]));
}
}

HashTable::HashTable(std::size_t initialCapacity)
    : table(nextPrime(initialCapacity), nullptr), entries(0) {}

HashTable::~HashTable() {
    for (HashNode* head : table) {
        while (head != nullptr) {
            HashNode* next = head->next;
            delete head;
            head = next;
        }
    }
}

std::size_t HashTable::hashFunction(const std::string& key) {
    std::size_t hash = 0;
    for (char character : key) {
        hash = (hash * 31U + static_cast<unsigned char>(character));
    }
    return hash;
}

std::size_t HashTable::nextPrime(std::size_t value) {
    if (value < 2) value = 2;
    if (value % 2 == 0) ++value;
    while (!isPrime(value)) value += 2;
    return value;
}

void HashTable::rehash(std::size_t newCapacity) {
    std::vector<HashNode*> oldTable = table;
    table.assign(newCapacity, nullptr);
    entries = 0;
    for (HashNode* head : oldTable) {
        while (head != nullptr) {
            HashNode* next = head->next;
            std::size_t index =
                hashFunction(head->key) % table.size();
            head->next = table[index];
            table[index] = head;
            ++entries;
            head = next;
        }
    }
}

bool HashTable::insert(const Facility& facility) {
    std::string key = facility.getID();
    if (!validFacilityId(key)) return false;
    for (char& character : key) {
        character = static_cast<char>(std::toupper(
            static_cast<unsigned char>(character)));
    }

    std::size_t index = hashFunction(key) % table.size();
    for (HashNode* node = table[index]; node != nullptr; node = node->next) {
        if (node->key == key) return false;
    }
    HashNode* node = new HashNode;
    node->key = key;
    node->facility = facility;
    node->next = table[index];
    table[index] = node;
    ++entries;
    insertionOrder.push_back(facility);

    if (static_cast<double>(entries) / table.size() >= 0.75) {
        rehash(nextPrime(table.size() * 2));
    }
    return true;
}

bool HashTable::search(const std::string& id, Facility& result) const {
    std::string key = trim(id);
    if (!key.empty()) key[0] = static_cast<char>(std::toupper(
        static_cast<unsigned char>(key[0])));
    std::size_t index = hashFunction(key) % table.size();
    for (HashNode* node = table[index]; node != nullptr; node = node->next) {
        if (node->key == key) {
            result = node->facility;
            return true;
        }
    }
    return false;
}

void HashTable::displayAll() const {
    if (insertionOrder.empty()) {
        std::cout << "No facilities loaded." << std::endl;
        return;
    }
    for (const Facility& facility : insertionOrder) facility.display();
}

void HashTable::loadFromFile(
    const std::string& filename,
    const std::vector<std::string>& buildingNames) {
    std::ifstream input(filename.c_str());
    std::size_t accepted = 0;
    std::size_t rejected = 0;

    if (!input.is_open()) {
        std::cout << "Error: unable to open " << filename << "." << std::endl;
        std::cout << "Load summary: " << filename << ": 0 accepted, 0 rejected"
                  << std::endl;
        return;
    }

    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        std::string record = trim(line);
        if (record.empty() || record[0] == '#') continue;

        std::vector<std::string> fields;
        std::stringstream stream(record);
        std::string field;
        while (std::getline(stream, field, '|')) fields.push_back(trim(field));
        if (fields.size() != 4 || fields[0].empty() || fields[1].empty() ||
            fields[2].empty() || fields[3].empty()) {
            ++rejected;
            std::cout << "Warning: " << filename << " line " << lineNumber
                      << ": malformed facility record." << std::endl;
            continue;
        }

        std::string id = fields[0];
        for (char& character : id) {
            character = static_cast<char>(std::toupper(
                static_cast<unsigned char>(character)));
        }
        if (!validFacilityId(id)) {
            ++rejected;
            std::cout << "Warning: " << filename << " line " << lineNumber
                      << ": invalid facility ID." << std::endl;
            continue;
        }

        bool knownBuilding = false;
        for (const std::string& building : buildingNames) {
            if (lower(trim(building)) == lower(fields[2])) {
                knownBuilding = true;
                fields[2] = building;
                break;
            }
        }
        if (!knownBuilding) {
            ++rejected;
            std::cout << "Warning: " << filename << " line " << lineNumber
                      << ": unknown building reference." << std::endl;
            continue;
        }

        Facility facility(id, fields[1], fields[2], fields[3]);
        if (!insert(facility)) {
            ++rejected;
            std::cout << "Warning: " << filename << " line " << lineNumber
                      << ": duplicate facility ID." << std::endl;
        } else {
            ++accepted;
        }
    }
    std::cout << "Load summary: " << filename << ": " << accepted
              << " accepted, " << rejected << " rejected" << std::endl;
}

std::size_t HashTable::getCapacity() const { return table.size(); }
std::size_t HashTable::getEntries() const { return entries; }
