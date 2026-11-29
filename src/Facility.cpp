#include "../include/FacilityRecords.h"

#include <iostream>

using namespace std;

Facility::Facility() {}

Facility::Facility(const std::string& facilityId,
                   const std::string& facilityName,
                   const std::string& buildingName,
                   const std::string& facilityCategory)
    : id(facilityId), name(facilityName),
      building(buildingName), category(facilityCategory) {}

std::string Facility::getID() const {
    return id;
}

std::string Facility::getName() const {
    return name;
}

std::string Facility::getBuilding() const {
    return building;
}

std::string Facility::getCategory() const {
    return category;
}

void Facility::display() const {
    cout << id << " | " << name << " | " << building << " | " << category
         << endl;
}

