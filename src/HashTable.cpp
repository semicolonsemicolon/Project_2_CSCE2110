

    
  
#include "../include/HashTable.h"
#include "../include/CampusGraph.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <fstream>
#include <iomanip>

using namespace std;

namespace {

string trim(const string& value) {
    string::size_type first = 0;
    while (first < value.size() &&
           isspace(static_cast<unsigned char>(value[first]))) {
        ++first;
    }
    string::size_type last = value.size();
    while (last > first &&
           isspace(static_cast<unsigned char>(value[last - 1]))) {
        --last;
    }
    return value.substr(first, last - first);
}

string uppercase(const string& value) {
    string result = value;
    for (string::size_type i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

bool validId(const string& id) {
    if (id.size() != 4 || id[0] != 'F') {
        return false;
    }
    for (int i = 1; i < 4; ++i) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) {
            return false;
        }
    }
    return true;
}

bool sameText(const string& first, const string& second) {
    string a = trim(first);
    string b = trim(second);
    transform(a.begin(), a.end(), a.begin(), [](unsigned char c) {
        return static_cast<char>(tolower(c));
    });
    transform(b.begin(), b.end(), b.begin(), [](unsigned char c) {
        return static_cast<char>(tolower(c));
    });
    return a == b;
}

}

HashTable::HashTable() : capacity(101), entries(0), collisions(0) {
    table.assign(capacity, list<HashNode>());
}

int HashTable::hashFunction(const string& key) const {
    unsigned int sum = 0;
    for (string::size_type i = 0; i < key.size(); ++i) {
        sum = sum + static_cast<unsigned char>(toupper(
                   static_cast<unsigned char>(key[i]))) * (i + 1);
    }
    return static_cast<int>(sum % capacity);
}

bool HashTable::Insert(const Facility& facility) {
    string id = uppercase(trim(facility.getID()));
    if (!validId(id)) {
        return false;
    }
    if (entries >= capacity) {
        return false;
    }
    for (list<HashNode>::iterator it = table[hashFunction(id)].begin();
         it != table[hashFunction(id)].end(); ++it) {
        if (it->key == id) {
            return false;
        }
    }

    int bucket = hashFunction(id);
    if (!table[bucket].empty()) {
        ++collisions;
    }
    Facility storedFacility(id, facility.getName(),
                            facility.getBuilding(), facility.getCategory());

