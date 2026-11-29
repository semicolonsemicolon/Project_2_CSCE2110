#include "../include/CampusGraph.h"
#include "../include/DepartmentTree.h"
#include "../include/HashTable.h"

#include <cerrno>
#include <cstdlib>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/stat.h>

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

bool directoryExists(const std::string& path) {
    struct stat information;
    return stat(path.c_str(), &information) == 0 &&
           S_ISDIR(information.st_mode);
}

bool readChoice(int& choice) {
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    line = trim(line);
    if (line.empty()) return false;
    std::stringstream stream(line);
    if (!(stream >> choice)) return false;
    std::string extra;
    return !(stream >> extra);
}

std::string joinPath(const std::string& directory,
                     const std::string& filename) {
    if (directory.empty()) return filename;
    if (directory[directory.size() - 1] == '/' ||
        directory[directory.size() - 1] == '\\') {
        return directory + filename;
    }
    return directory + "/" + filename;
}
}

int main(int argc, char* argv[]) {
    std::string dataDirectory = "data";
    for (int i = 1; i < argc; ++i) {
        std::string argument = argv[i];
        if ((argument == "-d" || argument == "--datadir") && i + 1 < argc) {
            dataDirectory = argv[++i];
        }
    }
    if (!directoryExists(dataDirectory) && directoryExists("../data")) {
        dataDirectory = "../data";
    }
    std::cout << "Using data directory: " << dataDirectory << std::endl;

    CampusGraph campusGraph;
    campusGraph.loadFromFiles(dataDirectory);

    HashTable facilities;
    facilities.loadFromFile(joinPath(dataDirectory, "facilities.txt"),
                            campusGraph.getBuildingNames());

    DepartmentTree departments;
    departments.LoadFromFile(joinPath(dataDirectory, "departments.txt"));

    bool running = true;
    while (running) {
        std::cout << "\n=== Smart Campus Navigation ===" << std::endl;
        std::cout << "1. View all facilities" << std::endl;
        std::cout << "2. Search facility by ID" << std::endl;
        std::cout << "3. View campus graph" << std::endl;
        std::cout << "4. Display graph counts and degrees" << std::endl;
        std::cout << "5. Find reachable buildings with BFS" << std::endl;
        std::cout << "6. Add department" << std::endl;
        std::cout << "7. Search department" << std::endl;
        std::cout << "8. Display department hierarchy" << std::endl;
        std::cout << "9. Run preorder traversal" << std::endl;
        std::cout << "10. Run postorder traversal" << std::endl;
        std::cout << "11. Exit" << std::endl;
        std::cout << "Enter option (1-11): ";

        int choice = 0;
        if (!readChoice(choice)) {
            std::cout << "Invalid input. Enter a number from 1 to 11." << std::endl;
            continue;
        }
        if (choice < 1 || choice > 11) {
            std::cout << "Invalid input. Enter a number from 1 to 11." << std::endl;
            continue;
        }

        if (choice == 1) {
            facilities.displayAll();
        } else if (choice == 2) {
            std::cout << "Enter facility ID: ";
            std::string id;
            std::getline(std::cin, id);
            Facility result;
            if (facilities.search(trim(id), result)) {
                result.display();
            } else {
                std::cout << "Facility not found." << std::endl;
            }
        } else if (choice == 3) {
            campusGraph.DisplayAdjacencyList();
        } else if (choice == 4) {
            campusGraph.ViewGraphStats();
        } else if (choice == 5) {
            std::cout << "Enter start building: ";
            std::string name;
            std::getline(std::cin, name);
            Building* start = campusGraph.GetBuildingByName(trim(name));
            if (start == nullptr) {
                std::cout << "Building not found." << std::endl;
            } else {
                campusGraph.GetReachableBuildings(start);
            }
        } else if (choice == 6) {
            std::cout << "Enter department name: ";
            std::string name;
            std::getline(std::cin, name);
            std::string parentName;
            if (!departments.IsEmpty()) {
                std::cout << "Enter parent department: ";
                std::getline(std::cin, parentName);
            }
            std::string error;
            if (departments.AddDepartment(name, parentName, error)) {
                std::cout << "Department added." << std::endl;
            } else {
                std::cout << "Unable to add department: " << error << std::endl;
            }
        } else if (choice == 7) {
            std::cout << "Enter department name: ";
            std::string name;
            std::getline(std::cin, name);
            std::string departmentName;
            std::string parentName;
            int childCount = 0;
            int depth = 0;
            if (departments.SearchDepartment(trim(name), departmentName,
                                              parentName, childCount, depth)) {
                std::cout << "Department: " << departmentName << std::endl;
                std::cout << "Parent: " << parentName << std::endl;
                std::cout << "Child count: " << childCount << std::endl;
                std::cout << "Depth: " << depth << std::endl;
            } else {
                std::cout << "Department not found." << std::endl;
            }
        } else if (choice == 8) {
            departments.DisplayHierarchy();
        } else if (choice == 9) {
            departments.DisplayPreorder();
        } else if (choice == 10) {
            departments.DisplayPostorder();
        } else if (choice == 11) {
            running = false;
        }
    }
    return 0;
}
