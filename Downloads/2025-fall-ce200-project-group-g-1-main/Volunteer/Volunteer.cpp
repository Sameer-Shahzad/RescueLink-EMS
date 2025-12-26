#include "Volunteer.h"
#include "../HeadOffice/HeadOffice.h"
#include "../Station/Station.h"
#include "../DataStructures/Sorting/MergeSort/MergeSort.h"
#include "../nlohmann/json.hpp"
#include <fstream>

using json = nlohmann::json;
using namespace std;

VolunteerPortal::VolunteerPortal(Volunteer* vol, Station* st) {
    volunteer = vol;
    station = st;
    hq = HeadOffice::getInstance();
}

void VolunteerPortal::viewProfile() {
    cout << endl << "*** VOLUNTEER PROFILE ***" << endl;
    cout << "Badge ID: " << volunteer->badgeID << endl;
    cout << "Name: " << volunteer->name << endl;
    cout << "Role: " << volunteer->role << endl;
    cout << "Fatigue: " << volunteer->fatigue << "%" << endl;
    cout << "Status: " << volunteer->status << endl;
    cout << "Missions Completed: " << volunteer->missionsCompleted << endl;
}

void VolunteerPortal::viewAssignedMission() {
    if (volunteer->currentMissionID == 0) {
        cout << endl << "ERROR No mission assigned!" << endl;
        return;
    }
    
    
    DynamicArray<SOS*>* missions = hq->getVolunteerMissions(volunteer->badgeID);
    SOS* currentMission = nullptr;
    SOS* placeholderMission = nullptr;
    
    for (int i = 0; i < missions->getSize(); i++) {
        if (missions->get(i)->requestID == volunteer->currentMissionID) {
            currentMission = missions->get(i);
            break;
        }
    }
    
    
    if (!currentMission) {
        ifstream file("Data/requests.json");
        if (file.is_open()) {
            json j;
            file >> j;
            file.close();
            
            if (j.contains("requests")) {
                for (auto& req : j["requests"]) {
                    if (req["requestID"] == volunteer->currentMissionID) {
                        placeholderMission = new SOS();
                        placeholderMission->requestID = req["requestID"];
                        placeholderMission->severity = req["severity"];
                        placeholderMission->locationID = req["locationID"];
                        placeholderMission->status = req["status"];
                        placeholderMission->assignedStation = req.contains("assignedStation") ? req["assignedStation"].get<string>() : "Unknown";
                        
                        if (req.contains("buildingAddress")) {
                            placeholderMission->buildingAddress = req["buildingAddress"];
                        }
                        
                        currentMission = placeholderMission;
                        break;
                    }
                }
            }
        }
    }
    
    cout << endl << "========================================" << endl;
    cout << "      ASSIGNED MISSION DETAILS" << endl;
    cout << "========================================" << endl;
    
    if (currentMission) {
        cout << "Mission ID: #" << currentMission->requestID << endl;
        cout << "Severity: " << currentMission->severity << "/10" << endl;
        cout << "Location: Zone " << currentMission->locationID << endl;
        cout << "Address: " << currentMission->buildingAddress << endl;
        cout << "Status: " << currentMission->status << endl;
        cout << "Station: " << currentMission->assignedStation << endl;
    } else {
        cout << "Mission ID: #" << volunteer->currentMissionID << endl;
        cout << "Status: " << volunteer->status << endl;
    }
    
    cout << "========================================" << endl;
    
    delete missions;
    if (placeholderMission) {
        delete placeholderMission;
    }
}


void VolunteerPortal::selectResourceAndStart() {
    if (volunteer->currentMissionID == 0) {
        cout << endl << "[ERROR] No mission assigned!" << endl;
        return;
    }
    
    
    if (volunteer->status == "ON_MISSION" || (volunteer->status == "ASSIGNED" && !volunteer->selectedResource.empty())) {
        cout << endl << "[ERROR] Mission already started!" << endl;
        cout << "You have already selected resources." << endl;
        cout << "Selected: " << volunteer->selectedResource << endl;
        return;
    }
    
    cout << endl << "========================================" << endl;
    cout << "      RESOURCE SELECTION MENU" << endl;
    cout << "========================================" << endl;
    cout << "Select resources needed for your mission." << endl;
    cout << "You can select multiple resources." << endl;
    
    
    string selectedResources = "";
    int totalSelected = 0;
    
    while (true) {
        
        DynamicArray<Resource*>* resources = station->getAllResources();
        
        if (resources->isEmpty()) {
            cout << endl << "[ERROR] No resources available at this station!" << endl;
            delete resources;
            break;
        }
        
        
        cout << endl << "========================================" << endl;
        cout << "Available Resources:" << endl;
        cout << "----------------------------------------" << endl;
        for (int i = 0; i < resources->getSize(); i++) {
            Resource* res = resources->get(i);
            cout << (i + 1) << ". " << res->name;
            cout << " (Available: " << res->quantity << ")";
            cout << " [" << res->type << "]" << endl;
        }
        cout << "0. Done (Start Mission)" << endl;
        cout << "========================================" << endl;
        
        if (totalSelected > 0) {
            cout << "Resources Selected: " << selectedResources << endl;
            cout << "========================================" << endl;
        }
        
        
        int choice;
        cout << "Select Resource Number: ";
        cin >> choice;
        
        
        if (choice == 0) {
            if (totalSelected == 0) {
                cout << endl << "[ERROR] You must select at least one resource!" << endl;
                delete resources;
                continue;
            }
            
            
            volunteer->status = "ON_MISSION";
            volunteer->selectedResource = selectedResources;
            
            
            hq->updateMissionStatus(volunteer->currentMissionID, "IN_PROGRESS");
            
            
            station->saveVolunteer(volunteer);
            station->saveInventory();
            
            cout << endl << "========================================" << endl;
            cout << "[OK] Mission Started!" << endl;
            cout << "----------------------------------------" << endl;
            cout << "Resources Allocated: " << selectedResources << endl;
            cout << "Mission Status: IN PROGRESS" << endl;
            cout << "========================================" << endl;
            
            delete resources;
            break;
        }
        
        
        if (choice < 1 || choice > resources->getSize()) {
            cout << endl << "[ERROR] Invalid choice!" << endl;
            delete resources;
            continue;
        }
        
        
        Resource* selectedRes = resources->get(choice - 1);
        
        if (selectedRes->quantity <= 0) {
            cout << endl << "[ERROR] Resource not available!" << endl;
            delete resources;
            continue;
        }
        
        
        int quantity;
        cout << "Enter Quantity (Available: " << selectedRes->quantity << "): ";
        cin >> quantity;
        
        if (quantity <= 0) {
            cout << endl << "error Invalid quantity!" << endl;
            delete resources;
            continue;
        }
        
        if (quantity > selectedRes->quantity) {
            cout << endl << "error Not enough quantity available!" << endl;
            cout << "Available: " << selectedRes->quantity << endl;
            delete resources;
            continue;
        }
        
        
        Resource* actualRes = station->getResource(selectedRes->name);
        if (actualRes) {
            
            actualRes->quantity -= quantity;
            station->saveInventory();
        }
        
        
        if (totalSelected > 0) {
            selectedResources += ", ";
        }
        selectedResources += selectedRes->name;
        selectedResources += " x";
        selectedResources += (char)('0' + quantity);
        totalSelected++;
        
         
        if (volunteer->selectedResource.empty()) {
            volunteer->selectedResource = selectedRes->name;
            volunteer->selectedResource += ":";
            volunteer->selectedResource += (char)('0' + quantity);
        } else {
            volunteer->selectedResource += ",";
            volunteer->selectedResource += selectedRes->name;
            volunteer->selectedResource += ":";
            volunteer->selectedResource += (char)('0' + quantity);
        }
        
        cout << endl << "OK Added: " << selectedRes->name << " x" << quantity << endl;
        
        delete resources;
    }
    
    
    cout << endl << "OK Resources allocated successfully!" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Resources: " << volunteer->selectedResource << endl;
    cout << "Mission Status: IN PROGRESS" << endl;
    cout << "========================================" << endl;
    
    
    DynamicArray<SOS*>* missions = hq->getVolunteerMissions(volunteer->badgeID);
    SOS* currentMission = nullptr;
    
    for (int i = 0; i < missions->getSize(); i++) {
        if (missions->get(i)->requestID == volunteer->currentMissionID) {
            currentMission = missions->get(i);
            break;
        }
    }
    
  if (currentMission) {
    cout << endl << "Calculating Optimal Route..." << endl;
    Graph* cityMap = hq->getCityMap();
    
    int stationZone = station->getNodeID();
    int missionZone = currentMission->locationID;
    
    if (stationZone == missionZone) {
        
        cout << endl << "========================================" << endl;
        cout << "      NAVIGATION ROUTE" << endl;
        cout << "========================================" << endl;
        cout << "From: Zone " << stationZone;
        cout << " (" << cityMap->getNodeName(stationZone) << ")" << endl;
        cout << "To: Zone " << missionZone;
        cout << " (" << cityMap->getNodeName(missionZone) << ")" << endl;
        
        if (!currentMission->buildingAddress.empty()) {
            cout << "Address: " << currentMission->buildingAddress << endl;
        }
        
        cout << "Total Distance: 2 km" << endl;
        cout << "========================================" << endl;
        cout << "Route:" << endl;
        cout << "  START/DESTINATION: Zone " << stationZone;
        cout << " (" << cityMap->getNodeName(stationZone) << ")" << endl;
        
        if (!currentMission->buildingAddress.empty()) {
            cout << "     Address: " << currentMission->buildingAddress << endl;
        }
        cout << "========================================" << endl;
    } else {
        
        cityMap->displayShortestPath(stationZone, missionZone, currentMission->buildingAddress);
    }


}
    delete missions;
}

void VolunteerPortal::viewNavigationRoute() {
    if (volunteer->currentMissionID == 0) {
        cout << endl << "[ERROR] No mission assigned!" << endl;
        return;
    }
    
    
    DynamicArray<SOS*>* missions = hq->getVolunteerMissions(volunteer->badgeID);
    SOS* currentMission = nullptr;
    
    for (int i = 0; i < missions->getSize(); i++) {
        if (missions->get(i)->requestID == volunteer->currentMissionID) {
            currentMission = missions->get(i);
            break;
        }
    }
    

    SOS* placeholderMission = nullptr;
    if (!currentMission) {

        ifstream file("Data/requests.json");
        if (file.is_open()) {
            json j;
            file >> j;
            file.close();
            
            if (j.contains("requests")) {
                for (auto& req : j["requests"]) {
                    if (req["requestID"] == volunteer->currentMissionID) {
                        placeholderMission = new SOS();
                        placeholderMission->requestID = req["requestID"];
                        placeholderMission->severity = req["severity"];
                        placeholderMission->locationID = req["locationID"];
                        placeholderMission->status = req["status"];
                        
                        if (req.contains("buildingAddress")) {
                            placeholderMission->buildingAddress = req["buildingAddress"];
                        }
                        if (req.contains("description")) {
                            placeholderMission->description = req["description"];
                        }
                        
                        currentMission = placeholderMission;
                        break;
                    }
                }
            }
        }
    }
    
    if (!currentMission) {
        cout << endl << "[ERROR] Mission details not found!" << endl;
        delete missions;
        return;
    }
    
    
    cout << endl << "========================================" << endl;
cout << "      NAVIGATION TO MISSION" << endl;
cout << "========================================" << endl;
cout << "Mission ID: #" << volunteer->currentMissionID << endl;
cout << "Severity: " << currentMission->severity << "/10" << endl;
cout << "Status: " << volunteer->status << endl;


Graph* cityMap = hq->getCityMap();
int stationZone = station->getNodeID();
int missionZone = currentMission->locationID;

if (stationZone == missionZone) {
    
    cout << endl << "========================================" << endl;
    cout << "      NAVIGATION ROUTE" << endl;
    cout << "========================================" << endl;
    cout << "From: Zone " << stationZone;
    cout << " (" << cityMap->getNodeName(stationZone) << ")" << endl;
    cout << "To: Zone " << missionZone;
    cout << " (" << cityMap->getNodeName(missionZone) << ")" << endl;
    
    if (!currentMission->buildingAddress.empty()) {
        cout << "Address: " << currentMission->buildingAddress << endl;
    }
    
    cout << "Total Distance: 2 km" << endl;
    cout << "========================================" << endl;
    cout << "Route:" << endl;
    cout << "  START/DESTINATION: Zone " << stationZone;
    cout << " (" << cityMap->getNodeName(stationZone) << ")" << endl;
    
    if (!currentMission->buildingAddress.empty()) {
        cout << "     Address: " << currentMission->buildingAddress << endl;
    }
    cout << "========================================" << endl;
} else {
    
    cityMap->displayShortestPath(stationZone, missionZone, currentMission->buildingAddress);
}

delete missions;
if (placeholderMission) {
    delete placeholderMission;
}
}
void VolunteerPortal::completeMission() {
    if (volunteer->currentMissionID == 0) {
        cout << endl << "[ERROR] No mission to complete!" << endl;
        return;
    }
    
    if (volunteer->status != "ON_MISSION" && volunteer->status != "ASSIGNED") {
        cout << endl << "[ERROR] Mission not started or invalid status!" << endl;
        cout << "Please select a resource and start the mission." << endl;
        return;
    }
    
    if (volunteer->selectedResource.empty()) {
        cout << endl << "[ERROR] No resource was selected!" << endl;
        cout << "Please select a resource first." << endl;
        return;
    }
    
    int missionID = volunteer->currentMissionID;
    string resourceData = volunteer->selectedResource;
    
    cout << endl << "========================================" << endl;
    cout << "  MISSION COMPLETION" << endl;
    cout << "========================================" << endl;
    cout << "Mission ID: #" << missionID << endl;
    cout << "----------------------------------------" << endl;
    cout << "Returning Resources to Inventory:" << endl;
    
    string currentResource = "";
    for (size_t i = 0; i <= resourceData.length(); i++) {
        if (i == resourceData.length() || resourceData[i] == ',') {
            if (!currentResource.empty()) {
                
                size_t colonPos = currentResource.find(':');
                if (colonPos != string::npos) {
                    string resName = currentResource.substr(0, colonPos);
                    int qty = currentResource[colonPos + 1] - '0';
                    
                    
                    station->restoreResource(resName, qty);
                }
                currentResource = "";
            }
        } else {
            currentResource += resourceData[i];
        }
    }
    
    
    hq->updateMissionResources(missionID, resourceData);
    
    
    hq->completeMission(missionID);
    
    
    volunteer->completeMission();
    volunteer->selectedResource = "";
    
    
    station->saveVolunteer(volunteer);
    
    cout << "----------------------------------------" << endl;
    cout << "[OK] Mission completed successfully!" << endl;
    cout << "Fatigue Level: " << volunteer->fatigue << "%" << endl;
    cout << "Total Missions: " << volunteer->missionsCompleted << endl;
    cout << "========================================" << endl;
}

void VolunteerPortal::takeFatigueBreak() {
    volunteer->decreaseFatigue(30);
    
    
    station->saveVolunteer(volunteer);
}

void VolunteerPortal::viewAnalytics() {
    cout << endl << "========================================" << endl;
    cout << "      VOLUNTEER ANALYTICS" << endl;
    cout << "========================================" << endl;
    cout << "Badge ID             : " << volunteer->badgeID << endl;
    cout << "Name                 : " << volunteer->name << endl;
    cout << "Role                 : " << volunteer->role << endl;
    cout << "Missions Completed   : " << volunteer->missionsCompleted << endl;
    cout << "Current Fatigue      : " << volunteer->fatigue << "%" << endl;
    cout << "Status               : " << volunteer->status << endl;
    cout << "========================================" << endl;
}

void VolunteerPortal::showMenu() {
    int choice;
    
    while (true) {
        cout << endl << "========================================" << endl;
        cout << "      VOLUNTEER PORTAL" << endl;
        cout << "      " << volunteer->name << " (Badge: " << volunteer->badgeID << ")" << endl;
        cout << "========================================" << endl;
        cout << "1. View Profile" << endl;
        cout << "2. View Assigned Mission" << endl;
        cout << "3. Select Resource & Start Mission" << endl;
        cout << "4. View Navigation Route" << endl;
        cout << "5. Complete Mission" << endl;
        cout << "6. Take Fatigue Break" << endl;
        cout << "7. View Analytics" << endl;
        cout << "8. Logout" << endl;
        cout << "========================================" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        if (choice == 1) {
            viewProfile();
        } else if (choice == 2) {
            viewAssignedMission();
        } else if (choice == 3) {
            selectResourceAndStart();
        } else if (choice == 4) {
            viewNavigationRoute();
        } else if (choice == 5) {
            completeMission();
        } else if (choice == 6) {
            takeFatigueBreak();
        } else if (choice == 7) {
            viewAnalytics();
        } else if (choice == 8) {
            break;
        } else {
            cout << "[ERROR] Invalid choice!" << endl;
        }
        
        cout << endl << "Press Enter...";
        cin.ignore();
        cin.get();
    }
}
