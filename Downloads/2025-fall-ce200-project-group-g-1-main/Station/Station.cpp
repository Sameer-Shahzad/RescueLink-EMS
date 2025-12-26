#include "Station.h"
#include "../HeadOffice/HeadOffice.h"
#include "../DataStructures/Sorting/MergeSort/MergeSort.h"
#include "../nlohmann/json.hpp"
using json = nlohmann::json;

using namespace std;


bool compareVolunteer(Volunteer* const& a, Volunteer* const& b) {
    return a->fatigue < b->fatigue;
}

Station::Station(int id, string stationName, int location) {
    stationID = id;
    nodeID = location;
    name = stationName;
    totalMissions = 0;
    missionsRejected = 0;
    
    
    
    nextBadgeID = stationID * 1000 + 1;
    
    volunteers = new DynamicArray<Volunteer*>(20);
    inventory = new DynamicArray<Resource*>(50);
}

Station::~Station() {
    for (int i = 0; i < volunteers->getSize(); i++) {
        delete volunteers->get(i);
    }
    delete volunteers;
    delete inventory;
}

void Station::addVolunteer(Volunteer* vol) {
    volunteers->add(vol);
}

Volunteer* Station::searchVolunteer(int badgeID) {
    for (int i = 0; i < volunteers->getSize(); i++) {
        Volunteer* vol = volunteers->get(i);
        if (vol->badgeID == badgeID) {
            return vol;
        }
    }
    return nullptr;
}


Volunteer* Station::assignVolunteer() {
    MinHeap<Volunteer*> heap(100, compareVolunteer);
    
    
    for (int i = 0; i < volunteers->getSize(); i++) {
        Volunteer* vol = volunteers->get(i);
        if (vol->isAvailable()) {
            heap.insert(vol);
        }
    }
    
    if (heap.isEmpty()) {
        return nullptr;
    }
    
    
    Volunteer* assignedVol = heap.extractMin();
    assignedVol->status = "BUSY";
    assignedVol->increaseFatigue(20);
    
    return assignedVol;
}

bool Station::hasAvailableVolunteer() {
    for (int i = 0; i < volunteers->getSize(); i++) {
        if (volunteers->get(i)->isAvailable()) {
            return true;
        }
    }
    return false;
}

bool Station::hasAvailableVolunteerWithRole(string role) {
    for (int i = 0; i < volunteers->getSize(); i++) {
        Volunteer* vol = volunteers->get(i);
        if (vol->isAvailable() && vol->role == role) {
            return true;
        }
    }
    return false;
}

Volunteer* Station::assignVolunteerWithRole(string role) {
    MinHeap<Volunteer*> heap(100, compareVolunteer);
    
    
    for (int i = 0; i < volunteers->getSize(); i++) {
        Volunteer* vol = volunteers->get(i);
        if (vol->isAvailable() && vol->role == role) {
            heap.insert(vol);
        }
    }
    
    if (heap.isEmpty()) {
        return nullptr;
    }
    
    
    Volunteer* assignedVol = heap.extractMin();
    assignedVol->status = "BUSY";
    assignedVol->increaseFatigue(20);
    
    return assignedVol;
}

void Station::addResource() {
    string resName, resType;
    int qty;
    
    cout << endl << "--- ADD RESOURCE ---" << endl;
    cout << "Resource Name: ";
    cin.ignore();
    getline(cin, resName);
    cout << "Quantity: ";
    cin >> qty;
    cout << "Type (Vehicle/Medical/Equipment): ";
    cin.ignore();
    getline(cin, resType);
    
    if (qty <= 0) {
        cout << endl << "[ERROR] Invalid quantity!" << endl;
        return;
    }
    
    Resource* res = new Resource(resName, qty, resType);
    inventory->add(res);
    saveInventory();
    
    cout << endl << "[OK] Resource added successfully!" << endl;
}

void Station::updateResource() {
    cout << endl << "========================================" << endl;
    cout << "      RESOURCE UPDATE MENU" << endl;
    cout << "========================================" << endl;
    cout << "Update multiple resources." << endl;
    
    int totalUpdates = 0;
    
    while (true) {
        
        DynamicArray<Resource*>* resources = getAllResources();
        
        cout << endl << "========================================" << endl;
        cout << "Current Inventory:" << endl;
        cout << "----------------------------------------" << endl;
        
        if (resources->isEmpty()) {
            cout << "  [No resources available]" << endl;
            delete resources;
            break;
        }
        
        
        for (int i = 0; i < resources->getSize(); i++) {
            Resource* res = resources->get(i);
            cout << (i + 1) << ". " << res->name;
            cout << " - Quantity: " << res->quantity;
            cout << " [" << res->type << "]" << endl;
        }
        
        cout << "----------------------------------------" << endl;
        if (totalUpdates > 0) {
            cout << "Resources Updated: " << totalUpdates << endl;
        }
        cout << "========================================" << endl;
        
        cout << endl << "Select Resource to Update (0 = Done): ";
        int choice;
        cin >> choice;
        
        
        if (choice == 0) {
            if (totalUpdates > 0) {
                saveInventory();
                cout << endl << "========================================" << endl;
                cout << "[OK] All updates saved successfully!" << endl;
                cout << "Total resources updated: " << totalUpdates << endl;
                cout << "========================================" << endl;
            } else {
                cout << endl << "No changes made." << endl;
            }
            delete resources;
            break;
        }
        
        
        if (choice < 1 || choice > resources->getSize()) {
            cout << endl << "[ERROR] Invalid selection!" << endl;
            delete resources;
            continue;
        }
        
        
        Resource* selectedRes = resources->get(choice - 1);
        
        cout << endl << "Selected: " << selectedRes->name << endl;
        cout << "Current Quantity: " << selectedRes->quantity << endl;
        cout << "----------------------------------------" << endl;
        cout << "1. Add Quantity" << endl;
        cout << "2. Remove Quantity" << endl;
        cout << "0. Cancel" << endl;
        cout << "----------------------------------------" << endl;
        
        int action;
        cout << "Select Action: ";
        cin >> action;
        
        if (action == 0) {
            delete resources;
            continue;
        }
        
        if (action != 1 && action != 2) {
            cout << endl << "[ERROR] Invalid action!" << endl;
            delete resources;
            continue;
        }
        
        
        int qty;
        cout << "Enter Quantity: ";
        cin >> qty;
        
        if (qty <= 0) {
            cout << endl << "[ERROR] Quantity must be greater than 0!" << endl;
            delete resources;
            continue;
        }
        
        
        if (action == 1) {
            
            selectedRes->quantity += qty;
            cout << endl << "[OK] Added " << qty << " to " << selectedRes->name << endl;
            cout << "New Quantity: " << selectedRes->quantity << endl;
            totalUpdates++;
            
        } else if (action == 2) {
            
            if (qty > selectedRes->quantity) {
                cout << endl << "[ERROR] Cannot remove " << qty << " units!" << endl;
                cout << "Only " << selectedRes->quantity << " available." << endl;
                delete resources;
                continue;
            }
            
            selectedRes->quantity -= qty;
            cout << endl << "[OK] Removed " << qty << " from " << selectedRes->name << endl;
            cout << "New Quantity: " << selectedRes->quantity << endl;
            totalUpdates++;
        }
        
        delete resources;
    }
}

void Station::searchResource() {
    string resName;
    
    cout << endl << "--- SEARCH RESOURCE ---" << endl;
    cout << "Resource Name: ";
    cin.ignore();
    getline(cin, resName);
    
    
    Resource* res = nullptr;
    for (int i = 0; i < inventory->getSize(); i++) {
        Resource* current = inventory->get(i);
        if (current->name == resName) {
            res = current;
            break;
        }
    }
    
    if (res) {
        cout << endl << "*** FOUND ***" << endl;
        cout << "Name: " << res->name << endl;
        cout << "Quantity: " << res->quantity << endl;
        cout << "Type: " << res->type << endl;
    } else {
        cout << endl << "[ERROR] Not found!" << endl;
    }
}

Resource* Station::getResource(string name) {
    
    for (int i = 0; i < inventory->getSize(); i++) {
        Resource* res = inventory->get(i);
        if (res->name == name) {
            return res;
        }
    }
    return nullptr;
}

bool Station::checkResource(string name) {
    Resource* res = getResource(name);
    return (res && res->quantity > 0);
}

DynamicArray<Resource*>* Station::getAllResources() {
    DynamicArray<Resource*>* resList = new DynamicArray<Resource*>(20);
    
    
    for (int i = 0; i < inventory->getSize(); i++) {
        Resource* res = inventory->get(i);
        if (res && res->quantity > 0) {
            resList->add(res);
        }
    }
    
    return resList;
}

bool Station::loadInventory(string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) return false;
    
    json j;
    try {
        file >> j;
    } catch (...) {
        file.close();
        return false;
    }
    file.close();
    
    if (!j.contains("resources") || !j["resources"].is_array()) {
        return false;
    }
    
    for (auto& res : j["resources"]) {
        if (res.contains("name") && res.contains("quantity") && res.contains("type")) {
            string resName = res["name"].get<string>();
            int quantity = res["quantity"].get<int>();
            string resType = res["type"].get<string>();
            
            if (resName.length() > 0) {
                Resource* resource = new Resource(resName, quantity, resType);
                inventory->add(resource);
            }
        }
    }
    
    return true;
}

void Station::saveInventory() {
    string filename = "Data/inventory_station";
    filename += (char)('0' + stationID);
    filename += ".json";
    
    json j;
    json resourcesArray = json::array();
    
    
    for (int i = 0; i < inventory->getSize(); i++) {
        Resource* res = inventory->get(i);
        if (res) {
            json resJson;
            resJson["name"] = res->name;
            resJson["quantity"] = res->quantity;
            resJson["type"] = res->type;
            resourcesArray.push_back(resJson);
        }
    }
    
    j["resources"] = resourcesArray;
    
    ofstream file(filename.c_str());
    if (file.is_open()) {
        file << j.dump(2);
        file.close();
    }
}

void Station::showAllAvailableResources() {
    cout << endl << "========================================" << endl;
    cout << "     ALL AVAILABLE RESOURCES" << endl;
    cout << "     Station: " << name << endl;
    cout << "========================================" << endl;
    
    if (inventory->getSize() == 0) {
        cout << "  [Empty inventory - No resources available]" << endl;
    } else {
        cout << endl << "Resource Name          | Qty | Type" << endl;
        cout << "----------------------------------------" << endl;
        for (int i = 0; i < inventory->getSize(); i++) {
            Resource* res = inventory->get(i);
            if (res) {
                
                string name = res->name;
                if (name.length() < 23) {
                    name += string(23 - name.length(), ' ');
                } else if (name.length() > 23) {
                    name = name.substr(0, 23);
                }
                
                cout << name << "| " << res->quantity << " | " << res->type << endl;
            }
        }
        cout << "========================================" << endl;
        cout << "Total Resource Types: " << inventory->getSize() << endl;
    }
    
    cout << endl << "Press Enter...";
    cin.ignore();
    cin.get();
}

void Station::useResource(string name, int quantity) {
    
    for (int i = 0; i < inventory->getSize(); i++) {
        Resource* res = inventory->get(i);
        if (res && res->name == name) {
            if (res->quantity >= quantity) {
                res->quantity -= quantity;
                
                saveInventory();
                cout << "[OK] Resource '" << name << "' used (Qty: -" << quantity << ")" << endl;
                return;
            } else {
                cout << "[ERROR] Insufficient quantity! Available: " << res->quantity << endl;
                return;
            }
        }
    }
    cout << "[ERROR] Resource '" << name << "' not found in inventory!" << endl;
}

void Station::restoreResource(string name, int quantity) {
    
    for (int i = 0; i < inventory->getSize(); i++) {
        Resource* res = inventory->get(i);
        if (res && res->name == name) {
            res->quantity += quantity;
            
            saveInventory();
            cout << "[OK] Resource '" << name << "' restored (Qty: +" << quantity << ")" << endl;
            return;
        }
    }
    cout << "[INFO] Resource '" << name << "' not found, skipping restoration." << endl;
}


bool compareVolunteersByMissions(Volunteer* v1, Volunteer* v2) {
    return v1->missionsCompleted > v2->missionsCompleted;
}

bool compareVolunteersByFatigue(Volunteer* v1, Volunteer* v2) {
    return v1->fatigue < v2->fatigue;
}

void Station::viewAnalytics(HeadOffice* hq) {
    cout << endl << "========================================" << endl;
    cout << "      STATION ANALYTICS" << endl;
    cout << "========================================" << endl;
    
    int choice;
    cout << "1. Top Performers (by missions)" << endl;
    cout << "2. Volunteer Fatigue Levels" << endl;
    cout << "3. Volunteer Mission History" << endl;
    cout << "Choice: ";
    cin >> choice;
    
    if (choice == 1) {
        
        int size = volunteers->getSize();
        if (size == 0) {
            cout << endl << "No volunteers at this station." << endl;
            return;
        }
        
        Volunteer** volArray = new Volunteer*[size];
        for (int i = 0; i < size; i++) {
            volArray[i] = volunteers->get(i);
        }
        
        MergeSort<Volunteer*>::sort(volArray, size, compareVolunteersByMissions);
        
        cout << endl << "Top Performers:" << endl;
        for (int i = 0; i < size && i < 5; i++) {
            cout << (i+1) << ". " << volArray[i]->name;
            cout << " - " << volArray[i]->missionsCompleted << " missions" << endl;
        }
        
        delete[] volArray;
        
    } else if (choice == 2) {
        
        int size = volunteers->getSize();
        if (size == 0) {
            cout << endl << "No volunteers at this station." << endl;
            return;
        }
        
        Volunteer** volArray = new Volunteer*[size];
        for (int i = 0; i < size; i++) {
            volArray[i] = volunteers->get(i);
        }
        
        MergeSort<Volunteer*>::sort(volArray, size, compareVolunteersByFatigue);
        
        cout << endl << "Fatigue Levels (Lowest to Highest):" << endl;
        for (int i = 0; i < size; i++) {
            cout << (i+1) << ". " << volArray[i]->name;
            cout << " - " << volArray[i]->fatigue << "%" << endl;
        }
        
        delete[] volArray;
        
    } else if (choice == 3) {
        int badgeID;
        cout << "Enter Badge ID: ";
        cin >> badgeID;
        
        Volunteer* vol = searchVolunteer(badgeID);
        if (!vol) {
            cout << endl << "[ERROR] Volunteer not found!" << endl;
            return;
        }
        
        DynamicArray<SOS*>* missions = hq->getVolunteerMissions(badgeID);
        
        if (missions->isEmpty()) {
            cout << endl << "No completed missions." << endl;
            delete missions;
            return;
        }
        
        
        int size = missions->getSize();
        SOS** missionArray = new SOS*[size];
        for (int i = 0; i < size; i++) {
            missionArray[i] = missions->get(i);
        }
        
        auto compareBySeverity = [](SOS* m1, SOS* m2) -> bool {
            return m1->severity > m2->severity;
        };
        
        MergeSort<SOS*>::sort(missionArray, size, compareBySeverity);
        
        cout << endl << "Mission History for " << vol->name << ":" << endl;
        for (int i = 0; i < size; i++) {
            cout << (i+1) << ". Mission #" << missionArray[i]->requestID;
            cout << " | Severity: " << missionArray[i]->severity << endl;
        }
        
        delete[] missionArray;
        delete missions;
    }
}

void Station::displayResourcesMenu() {
    cout << endl << "Available Resources:" << endl;
    cout << "----------------------------------------" << endl;
    
    
    if (inventory->getSize() == 0) {
        cout << "  [Empty inventory]" << endl;
    } else {
        for (int i = 0; i < inventory->getSize(); i++) {
            Resource* res = inventory->get(i);
            if (res) {
                cout << "  " << res->name 
                     << " (Qty: " << res->quantity 
                     << ", Type: " << res->type << ")" << endl;
            }
        }
    }
}

void Station::displayStatus() {
    cout << endl << "--- " << name << " ---" << endl;
    cout << "Station ID: " << stationID << endl;
    cout << "Location: Zone " << nodeID << endl;
    cout << "Missions Completed: " << totalMissions << endl;
    cout << "Missions Rejected: " << missionsRejected << endl;
    
    cout << endl << "Volunteers (" << volunteers->getSize() << "):" << endl;
    for (int i = 0; i < volunteers->getSize(); i++) {
        Volunteer* vol = volunteers->get(i);
        cout << "  " << vol->badgeID << " - " << vol->name;
        cout << " [" << vol->status << "] ";
        cout << "Fatigue: " << vol->fatigue << "%" << endl;
    }
    
    cout << endl << "Resources:" << endl;
    if (inventory->getSize() == 0) {
        cout << "  [Empty inventory]" << endl;
    } else {
        for (int i = 0; i < inventory->getSize(); i++) {
            Resource* res = inventory->get(i);
            if (res) {
                cout << "  " << res->name 
                     << " (Qty: " << res->quantity 
                     << ", Type: " << res->type << ")" << endl;
            }
        }
    }
}

int Station::getID() {
    return stationID;
}

int Station::getNodeID() {
    return nodeID;
}

string Station::getName() {
    return name;
}

void Station::incrementMissions() {
    totalMissions++;
}

void Station::incrementRejections() {
    missionsRejected++;
}

string Station::selectRole() {
    cout << endl << "========================================" << endl;
    cout << "      SELECT VOLUNTEER ROLE" << endl;
    cout << "========================================" << endl;
    cout << "1. Medical" << endl;
    cout << "2. Rescue" << endl;
    cout << "3. Fire" << endl;
    cout << "4. Enter Custom Role" << endl;
    cout << "========================================" << endl;
    
    int choice;
    cout << "Select Role: ";
    cin >> choice;
    
    string role;
    
    if (choice == 1) {
        role = "Medical";
    } else if (choice == 2) {
        role = "Rescue";
    } else if (choice == 3) {
        role = "Fire";
    } else if (choice == 4) {
        cin.ignore();  
        cout << "Enter Custom Role: ";
        getline(cin, role);
        
        
        if (role.empty()) {
            cout << endl << "Empty role! Defaulting to Medical." << endl;
            role = "Medical";
        }
    } else {
        cout << endl << "Invalid choice! Defaulting to Medical." << endl;
        role = "Medical";
    }
    
    return role;
}

bool Station::badgeIDExists(int badgeID) {
    
    for (int i = 0; i < volunteers->getSize(); i++) {
        if (volunteers->get(i)->badgeID == badgeID) {
            return true;
        }
    }
    
    
    ifstream file("Data/volunteers.csv");
    if (!file.is_open()) return false;
    
    string line;
    getline(file, line); 
    
    while (getline(file, line)) {
        size_t pos = line.find(',');
        int existingID = atoi(line.substr(0, pos).c_str());
        
        if (existingID == badgeID) {
            file.close();
            return true;
        }
    }
    
    file.close();
    return false;
}

void Station::saveVolunteer(Volunteer* vol) {
    json j;
    
    
    ifstream inFile("Data/volunteers.json");
    if (inFile.is_open()) {
        try {
            inFile >> j;
        } catch (...) {
            
            j["volunteers"] = json::array();
        }
        inFile.close();
    } else {
        
        j["volunteers"] = json::array();
    }
    
    
    bool found = false;
    if (j.contains("volunteers") && j["volunteers"].is_array()) {
        for (auto& vol_obj : j["volunteers"]) {
            if (vol_obj.contains("badgeID") && vol_obj["badgeID"].get<int>() == vol->badgeID) {
                
                vol_obj["fatigue"] = vol->fatigue;
                vol_obj["missionsCompleted"] = vol->missionsCompleted;
                vol_obj["status"] = vol->status;
                vol_obj["currentMissionID"] = vol->currentMissionID;
                found = true;
                break;
            }
        }
    }
    
    
    if (!found) {
        json newVolunteer;
        newVolunteer["badgeID"] = vol->badgeID;
        newVolunteer["name"] = vol->name;
        newVolunteer["role"] = vol->role;
        newVolunteer["stationID"] = stationID;
        newVolunteer["fatigue"] = vol->fatigue;
        newVolunteer["missionsCompleted"] = vol->missionsCompleted;
        newVolunteer["status"] = vol->status;
        newVolunteer["currentMissionID"] = vol->currentMissionID;
        
        j["volunteers"].push_back(newVolunteer);
    }
    
    
    ofstream outFile("Data/volunteers.json");
    if (outFile.is_open()) {
        outFile << j.dump(2);
        outFile.close();
    }
}

void Station::setNextBadgeID(int id) {
    nextBadgeID = id;
}

void Station::removeVolunteer() {
    if (volunteers->isEmpty()) {
        cout << endl << "[ERROR] No volunteers at this station!" << endl;
        return;
    }
    
    cout << endl << "========================================" << endl;
    cout << "         REMOVE VOLUNTEER" << endl;
    cout << "========================================" << endl;
    
    
    cout << "Current Volunteers:" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < volunteers->getSize(); i++) {
        Volunteer* vol = volunteers->get(i);
        cout << "Badge #" << vol->badgeID << " - " << vol->name;
        cout << " (" << vol->role << ")" << endl;
    }
    cout << "----------------------------------------" << endl;
    
    int badgeID;
    cout << endl << "Enter Badge ID to Remove (0 to cancel): ";
    cin >> badgeID;
    
    if (badgeID == 0) {
        cout << "Cancelled." << endl;
        return;
    }
    
    
    int volunteerIndex = -1;
    Volunteer* volToRemove = nullptr;
    
    for (int i = 0; i < volunteers->getSize(); i++) {
        if (volunteers->get(i)->badgeID == badgeID) {
            volunteerIndex = i;
            volToRemove = volunteers->get(i);
            break;
        }
    }
    
    if (!volToRemove) {
        cout << endl << "[ERROR] Volunteer with Badge #" << badgeID << " not found at this station!" << endl;
        return;
    }
    
    
    cout << endl << "Are you sure you want to remove?" << endl;
    cout << "Badge: " << volToRemove->badgeID << endl;
    cout << "Name: " << volToRemove->name << endl;
    cout << "Role: " << volToRemove->role << endl;
    cout << endl << "1. Yes, Remove" << endl;
    cout << "2. No, Cancel" << endl;
    
    int confirm;
    cout << "Choice: ";
    cin >> confirm;
    
    if (confirm != 1) {
        cout << endl << "Removal cancelled." << endl;
        return;
    }
    
    
    string removedName = volToRemove->name;
    delete volToRemove;
    
    
    for (int i = volunteerIndex; i < volunteers->getSize() - 1; i++) {
        volunteers->set(i, volunteers->get(i + 1));
    }
    volunteers->removeLast();
    
    
    ifstream inFile("Data/volunteers.csv");
    ofstream outFile("Data/volunteers_temp.csv");
    
    if (inFile.is_open() && outFile.is_open()) {
        string line;
        getline(inFile, line); 
        outFile << line << endl; 
        
        while (getline(inFile, line)) {
            if (line.empty()) continue;
            
            size_t pos = line.find(',');
            int fileID = atoi(line.substr(0, pos).c_str());
            
            
            if (fileID != badgeID) {
                outFile << line << endl;
            }
        }
        
        inFile.close();
        outFile.close();
        
        
        remove("Data/volunteers.csv");
        rename("Data/volunteers_temp.csv", "Data/volunteers.csv");
    }
    
    cout << endl << "========================================" << endl;
    cout << "[OK] Volunteer removed successfully!" << endl;
    cout << "Badge: " << badgeID << endl;
    cout << "Name: " << removedName << endl;
    cout << "========================================" << endl;
}

void Station::showMenu() {
    HeadOffice* hq = HeadOffice::getInstance();
    int choice;
    
    while (true) {
        cout << endl << "========================================" << endl;
        cout << "  STATION: " << name << endl;
        cout << "========================================" << endl;
        cout << "1. View Station Status" << endl;
        cout << "2. Add Volunteer" << endl;
        cout << "3. Search Volunteer" << endl;
        cout << "4. Remove Volunteer" << endl;
        cout << "5. Add Resource" << endl;
        cout << "6. Update Resource" << endl;
        cout << "7. Search Resource" << endl;
        cout << "8. Show All Available Resources" << endl;
        cout << "9. View Analytics" << endl;
        cout << "10. Logout" << endl;
        cout << "========================================" << endl;
        cout << "Choice: ";
        cin >> choice;
        
        if (choice == 1) {
            displayStatus();
        } else if (choice == 2) {
            cin.ignore();
            
            cout << endl << "========================================" << endl;
            cout << "         ADD NEW VOLUNTEER" << endl;
            cout << "========================================" << endl;
            
            string vName;
            cout << "Volunteer Name: ";
            getline(cin, vName);
            
            
            int badgeID = nextBadgeID;
            
            
            while (badgeIDExists(badgeID)) {
                badgeID++;
            }
            
            
            nextBadgeID = badgeID + 1;
            
            
            string role = selectRole();
            
            
            Volunteer* vol = new Volunteer();
            vol->badgeID = badgeID;
            vol->name = vName;
            vol->role = role;
            
            addVolunteer(vol);
            
            cout << endl << "========================================" << endl;
            cout << "[OK] Volunteer added successfully!" << endl;
            cout << "----------------------------------------" << endl;
            cout << "Badge ID: " << badgeID << " (Auto-assigned)" << endl;
            cout << "Name: " << vName << endl;
            cout << "Role: " << role << endl;
            cout << "Station: " << name << endl;
            cout << "========================================" << endl;
            
            
            saveVolunteer(vol);
            
        } else if (choice == 3) {
            int badgeID;
            cout << endl << "Badge ID: ";
            cin >> badgeID;
            
            Volunteer* vol = searchVolunteer(badgeID);
            if (vol) {
                cout << endl << "*** FOUND ***" << endl;
                cout << "Badge: " << vol->badgeID << endl;
                cout << "Name: " << vol->name << endl;
                cout << "Role: " << vol->role << endl;
                cout << "Fatigue: " << vol->fatigue << "%" << endl;
                cout << "Status: " << vol->status << endl;
                cout << "Missions: " << vol->missionsCompleted << endl;
            } else {
                cout << endl << "[ERROR] Not found!" << endl;
            }
            
        } else if (choice == 4) {
            removeVolunteer();
            
        } else if (choice == 5) {
            addResource();
        } else if (choice == 6) {
            updateResource();
        } else if (choice == 7) {
            searchResource();
        } else if (choice == 8) {
            showAllAvailableResources();
        } else if (choice == 9) {
            viewAnalytics(hq);
        } else if (choice == 10) {
            break;
        }
        
        cout << endl << "Press Enter...";
        cin.ignore();
        cin.get();
    }
}
