#include <iostream>
#include <fstream>
#include <string>
#include "HeadOffice/HeadOffice.h"
#include "Station/Station.h"
#include "Volunteer/Volunteer.h"
#include "Public/Public.h"
#include "Authentication/Authentication.h"
#include "nlohmann/json.hpp"
#include <filesystem>

using namespace std;
using json = nlohmann::json;


void createDefaultFiles();
bool fileExists(string filename);
int loadStations(string filename, Station** stations, int maxStations);
void loadVolunteers(string filename, Station** stations, int stationCount);
void loadInventory(Station** stations, int stationCount);
void loadRequests(HeadOffice* hq, string filename);




int main() {
    cout << "========================================" << endl;
    cout << "  RESCUELINK - EMERGENCY RESPONSE" << endl;
    cout << "  Data Structures Project Group-G" << endl;
    cout << "========================================" << endl;
    
    
    filesystem::create_directories("Data");
    
    
    if (!fileExists("Data/city_map.json")) {
        cout << endl << "First Time Setup" << endl;
        cout << "Creating default configuration..." << endl;
        createDefaultFiles();
        cout << " Setup completed!" << endl << endl;
        cout << "Default Credentials:" << endl;
        cout << "  Admin: admin / admin123" << endl;
        cout << "  Station: station1 / pass1" << endl << endl;
        cout << "Press Enter...";
        cin.get();
    }
    
    
    cout << endl << "========================================" << endl;
    cout << "     LOADING SYSTEM" << endl;
    cout << "========================================" << endl;

    
    HeadOffice* hq = HeadOffice::getInstance();

    
    cout << " Loading city map...";
    if (!hq->loadCityMap("Data/city_map.json")) {
        cout << " FAILED" << endl;
        return 1;
    }
    cout << " OK" << endl;

    
    cout << " Loading stations...";
    Station* stations[10];                      
    int stationCount = loadStations("Data/stations.json", stations, 10);
    if (stationCount == 0) {
        cout << " FAILED" << endl;
        return 1;
    }
    for (int i = 0; i < stationCount; i++) {
        hq->addStation(stations[i]);            
    }
    cout << " OK (" << stationCount << " stations)" << endl;

    
    cout << " Loading volunteers...";
    loadVolunteers("Data/volunteers.json", stations, stationCount);
    cout << " OK" << endl;

    
    cout << " Loading inventory...";
    loadInventory(stations, stationCount);
    cout << " OK" << endl;

    
    cout << " Loading mission logs...";
    if (hq->loadLogs("Data/logs.json")) {
        cout << " OK" << endl;
    } else {
        cout << " OK (no previous logs)" << endl;
    }

    
    cout << " Loading requests...";
    loadRequests(hq, "Data/requests.json");
    cout << " OK" << endl;

    
    cout << " Loading users......";
    Authentication* auth = new Authentication(50);
    if (!auth->loadUsersFromFile("Data/users.json")) {
        
        cout << " created defaults...." << endl;
    } else {
        cout << " OK (" << auth->getUserCount() << " users)" << endl;
    }

    
    hq->loadRequestsToTree();
    hq->loadPendingRequestsFromFile();

    
    hq->restoreVolunteerAssignments();

    
    hq->recomputeStatistics();


cout << endl << "========================================" << endl;
cout << "     SYSTEM READY" << endl;
cout << "========================================" << endl;
cout << endl << "Press Enter...";
cin.get();


int choice;
bool running = true;

while (running) {
    
    cout << endl << "========================================" << endl;
    cout << "    RESCUELINK - MAIN MENU" << endl;
    cout << "========================================" << endl;
    cout << "1. Public Portal (Report Emergency)" << endl;
    cout << "2. Login as Head Office" << endl;
    cout << "3. Login as Station Manager" << endl;
    cout << "4. Login as Volunteer" << endl;
    cout << "5. Save & Exit" << endl;
    cout << "========================================" << endl;
    cout << "Choice: ";
    cin >> choice;
    
    
    if (cin.fail()) {
        cin.clear();  
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  
        cout << endl << "error Invalid input! Please enter a number (1-5)." << endl;
        cout << "Press Enter...";
        cin.get();
        continue;  
    }
    
    
    if (choice < 1 || choice > 5) {
        cout << endl << "error Invalid choice! Please select 1-5." << endl;
        cout << "Press Enter...";
        cin.ignore();
        cin.get();
        continue;  
    }
    
    if (choice == 1) {
        
        
        PublicPortal publicPortal;
        publicPortal.showMenu();
        
    } else if (choice == 2) {
        
        
        cout << endl << "--- HEAD OFFICE LOGIN ---" << endl;
        string username, password;
        
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;
        
        User* user = auth->authenticateUser(username, password);
        
        if (user && user->getRole() == "Admin") {
            cout << endl << " Login successful" << endl;
            cout << "Press Enter...";
            cin.ignore();
            cin.get();
            
            hq->showMenu();
        } else {
            
            cout << endl << "ERROR Invalid credentials!" << endl;
            cout << "Press Enter...";
            cin.ignore();
            cin.get();
        }
        
    } else if (choice == 3) {
        
        
        cout << endl << "--- STATION LOGIN ---" << endl;
        string username, password;
        
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;
        
        User* user = auth->authenticateUser(username, password);
        
        if (user && user->getRole() == "Station") {
            cout << endl << "[OK] Login successful!" << endl;
            cout << "Press Enter...";
            cin.ignore();
            cin.get();
            
            Station* userStation = nullptr;
            for (int i = 0; i < stationCount; i++) {
                if (stations[i]->getID() == user->getLinkedID()) {
                    userStation = stations[i];
                    break;
                }
            }
            
            if (userStation) {
                
                userStation->showMenu();
            }
        } else {
            
            cout << endl << "[ERROR] Invalid credentials!" << endl;
            cout << "Press Enter...";
            cin.ignore();
            cin.get();
        }
        
    } else if (choice == 4) {
        
        
        cout << endl << "--- VOLUNTEER LOGIN ---" << endl;
        int badgeID;
        
        cout << "Badge ID: ";
        cin >> badgeID;
        
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << endl << "[ERROR] Invalid Badge ID! Must be a number." << endl;
            cout << "Press Enter...";
            cin.get();
            continue;  
        }
        
        
        Volunteer* volunteer = nullptr;
        Station* volStation = nullptr;
        
        for (int i = 0; i < stationCount && !volunteer; i++) {
            volunteer = stations[i]->searchVolunteer(badgeID);
            if (volunteer) {
                volStation = stations[i];   
            }
        }
        
        if (volunteer) {
            cout << endl << " Welcome, " << volunteer->name << "!" << endl;
            cout << "Press Enter...";
            cin.ignore();
            cin.get();
            
            VolunteerPortal volPortal(volunteer, volStation);
            volPortal.showMenu();
        } else {
            cout << endl << "error Volunteer not found!" << endl;
            cout << "Press Enter...";
            cin.ignore();
            cin.get();
        }
        
    } else if (choice == 5) {
        
        
        cout << endl << "========================================" << endl;
        cout << "  SAVING SYSTEM STATE..." << endl;
        cout << "========================================" << endl;
        
        hq->saveLogs();
        hq->saveCityMap();
        
        for (int i = 0; i < stationCount; i++) {
            stations[i]->saveInventory();
        }
        cout << endl << "ok All data saved!" << endl;
        cout << endl << "Thank you for using RescueLink!" << endl;
        cout << "Stay safe. Save lives." << endl;
        cout << "========================================" << endl;
        
        running = false;                    
    }
}

delete hq;                                  
delete auth;                                
return 0;
}



bool fileExists(string filename) {
    ifstream file(filename.c_str());
    bool exists = file.is_open();               
    if (exists) file.close();                   
    return exists;
}


void createDefaultFiles() {
    
    json cityMap;
    cityMap["zones"] = {
        {{"nodeID", 0}, {"name", "Head Office"}, {"roads", {{{"destID", 1}, {"weight", 10}}, {{"destID", 4}, {"weight", 5}}}}},
        {{"nodeID", 1}, {"name", "Shahdara"}, {"roads", {{{"destID", 0}, {"weight", 10}}, {{"destID", 6}, {"weight", 8}}}}},
        {{"nodeID", 2}, {"name", "Thokar"}, {"roads", {{{"destID", 3}, {"weight", 6}}, {{"destID", 4}, {"weight", 7}}}}},
        {{"nodeID", 3}, {"name", "DHA"}, {"roads", {{{"destID", 2}, {"weight", 6}}, {{"destID", 4}, {"weight", 12}}, {{"destID", 5}, {"weight", 4}}}}},
        {{"nodeID", 4}, {"name", "Gulberg"}, {"roads", {{{"destID", 0}, {"weight", 5}}, {{"destID", 2}, {"weight", 7}}, {{"destID", 3}, {"weight", 12}}, {{"destID", 5}, {"weight", 3}}, {{"destID", 6}, {"weight", 10}}}}},
        {{"nodeID", 5}, {"name", "Liberty"}, {"roads", {{{"destID", 3}, {"weight", 4}}, {{"destID", 4}, {"weight", 3}}, {{"destID", 6}, {"weight", 5}}}}},
        {{"nodeID", 6}, {"name", "Johar Town"}, {"roads", {{{"destID", 1}, {"weight", 8}}, {{"destID", 4}, {"weight", 10}}, {{"destID", 5}, {"weight", 5}}}}}
    };
    
    ofstream mapFile("Data/city_map.json");
    if (mapFile.is_open()) {
        mapFile << cityMap.dump(2);
        mapFile.close();
    }
    
    
    json stations;
    stations["stations"] = {
        {{"stationID", 1}, {"name", "Alpha Station"}, {"nodeID", 1}},
        {{"stationID", 2}, {"name", "Beta Station"}, {"nodeID", 2}},
        {{"stationID", 3}, {"name", "Gamma Station"}, {"nodeID", 3}}
    };
    
    ofstream stationsFile("Data/stations.json");
    if (stationsFile.is_open()) {
        stationsFile << stations.dump(2);
        stationsFile.close();
    }
    
    
    json volunteers;
    volunteers["volunteers"] = {
        {{"badgeID", 1001}, {"name", "Ahmed Khan"}, {"role", "Medical"}, {"stationID", 1}},
        {{"badgeID", 1002}, {"name", "Sara Ali"}, {"role", "Fire"}, {"stationID", 1}},
        {{"badgeID", 2001}, {"name", "Usman Tariq"}, {"role", "Rescue"}, {"stationID", 2}},
        {{"badgeID", 2002}, {"name", "Fatima Noor"}, {"role", "Medical"}, {"stationID", 2}},
        {{"badgeID", 3001}, {"name", "Hassan Malik"}, {"role", "Fire"}, {"stationID", 3}},
        {{"badgeID", 3002}, {"name", "Ayesha Iqbal"}, {"role", "Rescue"}, {"stationID", 3}}
    };
    
    ofstream volsFile("Data/volunteers.json");
    if (volsFile.is_open()) {
        volsFile << volunteers.dump(2);
        volsFile.close();
    }
    
    
    json inv1;
    inv1["resources"] = {
        {{"name", "Ambulance"}, {"quantity", 3}, {"type", "Vehicle"}},
        {{"name", "FireTruck"}, {"quantity", 2}, {"type", "Vehicle"}},
        {{"name", "RescueVehicle"}, {"quantity", 2}, {"type", "Vehicle"}},
        {{"name", "Blood Bags"}, {"quantity", 50}, {"type", "Medical"}},
        {{"name", "Oxygen"}, {"quantity", 20}, {"type", "Medical"}}
    };
    
    ofstream inv1File("Data/inventory_station1.json");
    if (inv1File.is_open()) {
        inv1File << inv1.dump(2);
        inv1File.close();
    }
    
    json inv2;
    inv2["resources"] = {
        {{"name", "Ambulance"}, {"quantity", 2}, {"type", "Vehicle"}},
        {{"name", "FireTruck"}, {"quantity", 3}, {"type", "Vehicle"}},
        {{"name", "RescueVehicle"}, {"quantity", 1}, {"type", "Vehicle"}},
        {{"name", "Blood Bags"}, {"quantity", 30}, {"type", "Medical"}},
        {{"name", "First Aid Kit"}, {"quantity", 15}, {"type", "Medical"}}
    };
    
    ofstream inv2File("Data/inventory_station2.json");
    if (inv2File.is_open()) {
        inv2File << inv2.dump(2);
        inv2File.close();
    }
    
    json inv3;
    inv3["resources"] = {
        {{"name", "Ambulance"}, {"quantity", 4}, {"type", "Vehicle"}},
        {{"name", "FireTruck"}, {"quantity", 1}, {"type", "Vehicle"}},
        {{"name", "RescueVehicle"}, {"quantity", 3}, {"type", "Vehicle"}},
        {{"name", "Oxygen"}, {"quantity", 25}, {"type", "Medical"}},
        {{"name", "Defibrillator"}, {"quantity", 5}, {"type", "Medical"}}
    };
    
    ofstream inv3File("Data/inventory_station3.json");
    if (inv3File.is_open()) {
        inv3File << inv3.dump(2);
        inv3File.close();
    }
    
    
    json users;
    users["users"] = {
        {{"username", "admin"}, {"password", "admin123"}, {"role", "Admin"}, {"linkedID", -1}},
        {{"username", "station1"}, {"password", "pass1"}, {"role", "Station"}, {"linkedID", 1}},
        {{"username", "station2"}, {"password", "pass2"}, {"role", "Station"}, {"linkedID", 2}},
        {{"username", "station3"}, {"password", "pass3"}, {"role", "Station"}, {"linkedID", 3}}
    };
    
    ofstream usersFile("Data/users.json");
    if (usersFile.is_open()) {
        usersFile << users.dump(2);
        usersFile.close();
    }
    
    
    json requests;
    requests["requests"] = json::array();
    
    ofstream reqFile("Data/requests.json");
    if (reqFile.is_open()) {
        reqFile << requests.dump(2);
        reqFile.close();
    }
    
    
    json publicReq;
    publicReq["public_requests"] = json::array();
    
    ofstream pubReqFile("Data/public_requests.json");
    if (pubReqFile.is_open()) {
        pubReqFile << publicReq.dump(2);
        pubReqFile.close();
    }
}



int loadStations(string filename, Station** stations, int maxStations) {
    ifstream file(filename.c_str());
    if (!file.is_open()) return 0;              
    
    json j;
    file >> j;                                  
    file.close();
    
    if (!j.contains("stations")) return 0;     
    
    int count = 0;
    
    for (auto& station : j["stations"]) {
        if (count >= maxStations) break;        
        
        int stationID = station["stationID"];
        string name = station["name"];
        int nodeID = station["nodeID"];         
        
        
        stations[count] = new Station(stationID, name, nodeID);
        count++;
    }
    
    return count;                               
}


void loadVolunteers(string filename, Station** stations, int stationCount) {
    ifstream file(filename.c_str());
    if (!file.is_open()) return;                
    
    json j;
    file >> j;                                  
    file.close();
    
    if (!j.contains("volunteers")) return;     
    
    int maxBadgePerStation[10] = {0};          
    int loadedBadgeIDs[1000];                   
    int loadedCount = 0;
    
    
    for (auto& vol : j["volunteers"]) {
        int badgeID = vol["badgeID"];
        string name = vol["name"];
        string role = vol["role"];              
        int stationID = vol["stationID"];       
        
        
        int fatigue = vol.contains("fatigue") ? vol["fatigue"].get<int>() : 0;
        int missionsCompleted = vol.contains("missionsCompleted") ? vol["missionsCompleted"].get<int>() : 0;
        string status = vol.contains("status") ? vol["status"].get<string>() : "IDLE";
        int currentMissionID = vol.contains("currentMissionID") ? vol["currentMissionID"].get<int>() : 0;
        
        
        if (badgeID < 1000 || badgeID > 9999) continue;
        
        
        bool isDuplicate = false;
        for (int i = 0; i < loadedCount; i++) {
            if (loadedBadgeIDs[i] == badgeID) {
                isDuplicate = true;             
                break;
            }
        }
        
        if (isDuplicate) continue;              
        
        
        for (int i = 0; i < stationCount; i++) {
            if (stations[i]->getID() == stationID) {
                Volunteer* v = new Volunteer();
                v->badgeID = badgeID;
                v->name = name;
                v->role = role;
                v->fatigue = fatigue;           
                v->missionsCompleted = missionsCompleted;  
                v->status = status;             
                v->currentMissionID = currentMissionID;  
                stations[i]->addVolunteer(v);   
                
                
                if (loadedCount < 1000) {
                    loadedBadgeIDs[loadedCount] = badgeID;
                    loadedCount++;
                }
                
                
                int localID = badgeID % 1000;   
                if (localID > maxBadgePerStation[stationID]) {
                    maxBadgePerStation[stationID] = localID;
                }
                
                break;
            }
        }
    }
    
    
    for (int i = 0; i < stationCount; i++) {
        int sid = stations[i]->getID();
        
        int nextID = sid * 1000 + maxBadgePerStation[sid] + 1;
        if (nextID < sid * 1000 + 1) {
            nextID = sid * 1000 + 1;            
        }
        stations[i]->setNextBadgeID(nextID);    
    }
}


void loadInventory(Station** stations, int stationCount) {
    
    for (int i = 0; i < stationCount; i++) {
        string filename = "Data/inventory_station";
        filename += (char)('0' + stations[i]->getID());  
        filename += ".json";
        stations[i]->loadInventory(filename);  
    }
}


void loadRequests(HeadOffice* hq, string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) return;                
    
    json j;
    file >> j;                                  
    file.close();
    
    if (!j.contains("requests")) return;       
    
    int maxRequestID = 1000;                    
    
    
    for (auto& req : j["requests"]) {
        int requestID = req["requestID"];
        if (requestID > maxRequestID) {
            maxRequestID = requestID;           
        }
    }
    
    
    hq->setNextRequestID(maxRequestID + 1);
}

