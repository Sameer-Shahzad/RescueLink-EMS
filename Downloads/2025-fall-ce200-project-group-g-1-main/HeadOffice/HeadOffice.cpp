#include "HeadOffice.h"
#include "../Station/Station.h"
#include "../DataStructures/Sorting/MergeSort/MergeSort.h"
#include "../nlohmann/json.hpp"


using namespace std;
using json = nlohmann::json;

HeadOffice* HeadOffice::instance = nullptr;




HeadOffice::HeadOffice() {
    cityMap = nullptr;                          
    triageQueue = new PriorityQueue();           
    stations = new DynamicArray<Station*>(10);  
    completedMissions = new DynamicArray<SOS*>(100);  
    waitingRequests = new DynamicArray<SOS*>(100);    
    
    nextRequestID = 1001;                       
    totalRequests = 0;                          
    totalCompleted = 0;                         
    totalRejected = 0;                          
    pendingRequests = 0;                        
    assignedRequests = 0;                       
    currentRequiredRole = "";                   
    requestTree = new BST<SOS>();               
}




HeadOffice* HeadOffice::getInstance() {
    if (!instance) {
        instance = new HeadOffice();
    }
    return instance;
}




HeadOffice::~HeadOffice() {
    delete requestTree;                         
    if (cityMap) delete cityMap;                
    delete triageQueue;                         
    
    
    for (int i = 0; i < stations->getSize(); i++) {
        delete stations->get(i);
    }
    delete stations;
    
    
    for (int i = 0; i < completedMissions->getSize(); i++) {
        delete completedMissions->get(i);
    }
    delete completedMissions;
}





bool HeadOffice::loadCityMap(string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) return false;          
    
    json j;
    file >> j;                                  
    file.close();
    
    if (!j.contains("zones")) return false;    
    
    
    int maxNodeID = -1;
    for (auto& zone : j["zones"]) {
        int nodeID = zone["nodeID"];
        if (nodeID > maxNodeID) maxNodeID = nodeID;  
    }
    
    if (maxNodeID < 0) return false;            
    
    cityMap = new Graph(maxNodeID + 1);         
    return cityMap->loadFromJSON(filename);     
}

void HeadOffice::addStation(Station* station) {
    stations->add(station);
}


void HeadOffice::addNewZone() {
    string zoneName;
    cout << endl << "--- ADD NEW ZONE ---" << endl;
    cout << "Zone Name: ";
    cin.ignore();
    getline(cin, zoneName);
    
    if (cityMap->addZone(zoneName)) {
        cout << endl << "Zone added successfully!" << endl;
        cout << "Zone ID: " << (cityMap->getVertexCount() - 1) << endl;
        saveCityMap();
    } else {
        cout << endl << "Failed to add zone! Zone already exists." << endl;
    }
}


void HeadOffice::addNewRoad() {
    cout << endl << "--- ADD NEW ROAD ---" << endl;
    displayCityMap();
    
    int src, dest, weight;
    cout << endl << "Source Zone ID: ";
    cin >> src;
    cout << "Destination Zone ID: ";
    cin >> dest;
    cout << "Distance (km): ";
    cin >> weight;
    
    if (cityMap->addRoad(src, dest, weight)) {
        cout << endl << "Road added successfully!" << endl;
        saveCityMap();
    } else {
        cout << endl << "Failed to add road!" << endl;
    }
}

void HeadOffice::viewShortestPath() {
    cout << endl << "--- VIEW SHORTEST PATH ---" << endl;
    displayCityMap();
    
    int src, dest;
    cout << endl << "Source Zone ID: ";
    cin >> src;
    cout << "Destination Zone ID: ";
    cin >> dest;
    
    cityMap->displayShortestPath(src, dest);
}

void HeadOffice::saveCityMap() {
    if (cityMap) {
        cityMap->saveToJSON("Data/city_map.json");
        cout << "[OK] City map saved" << endl;
    }
}


int HeadOffice::createEmergency(int locationID, string buildingAddress, string requiredRole, int severity) {
    SOS* newRequest = new SOS();
    newRequest->requestID = nextRequestID++;
    newRequest->locationID = locationID;
    newRequest->buildingAddress = buildingAddress;
    newRequest->description = buildingAddress;
    newRequest->severity = severity;
    newRequest->requiredRole = requiredRole;
    newRequest->status = "PENDING";
    
    triageQueue->insert(newRequest);
    requestTree->insert(*newRequest);
    
    appendRequestToJSON(newRequest);
    
    cout << endl << "[OK] Emergency request created!" << endl;
    cout << "Request ID: #" << newRequest->requestID << endl;
    cout << "Location: Zone " << locationID;
    
    if (cityMap) {
        cout << " (" << cityMap->getNodeName(locationID) << ")";
    }
    cout << endl;
    cout << "Address: " << buildingAddress << endl;
    cout << "Severity: " << severity << "/10" << endl;
    cout << "Required Role: " << requiredRole << endl;
    
    return newRequest->requestID;
}



void HeadOffice::appendRequestToJSON(SOS* request) {
    json j;
    ifstream inFile("Data/requests.json");
    
    
    if (inFile.is_open()) {
        inFile >> j;
        inFile.close();
    } else {
        j["requests"] = json::array();
    }
    
    
    json req;
    req["requestID"] = request->requestID;
    req["severity"] = request->severity;
    req["locationID"] = request->locationID;
    req["status"] = request->status;
    req["requiredRole"] = request->requiredRole;
    req["buildingAddress"] = request->buildingAddress;
    
    j["requests"].push_back(req);
    
    
    ofstream outFile("Data/requests.json");
    if (outFile.is_open()) {
        outFile << j.dump(2);
        outFile.close();
    }
}


void HeadOffice::processNextEmergency() {
    
    tryPromoteWaitingRequests();

    if (triageQueue->isEmpty()) {               
        cout << endl << "No pending emergencies." << endl;
        return;
    }
    
    
    SOS* urgentRequest = triageQueue->extractMax();
    
    
    cout << endl << "========================================" << endl;
    cout << "  DISPATCHING EMERGENCY #" << urgentRequest->requestID << endl;
    cout << "========================================" << endl;
    cout << "Severity: " << urgentRequest->severity << "/10" << endl;
    cout << "Location: " << cityMap->getNodeName(urgentRequest->locationID) << endl;
    cout << "Description: " << urgentRequest->description << endl;
    cout << "Required Role: " << urgentRequest->requiredRole << endl;
    
    cout << endl << "[Running Dijkstra to find closest station...]" << endl;
    
    
    Station* assignedStation = nullptr;
    int minDistance = 999999;                   
    
    
    for (int i = 0; i < stations->getSize(); i++) {
        Station* station = stations->get(i);
        
        int distance = cityMap->getShortestDistance(urgentRequest->locationID, station->getNodeID());
        
        
        if (distance >= 999999) {
            cout << endl << "========================================" << endl;
            cout << "*** NO ROUTE AVAILABLE ***" << endl;
            cout << "Emergency Location: " << cityMap->getNodeName(urgentRequest->locationID) << endl;
            cout << "Station Location: " << station->getName() << endl;
            cout << "Please add a road between these zones!" << endl;
            cout << "========================================" << endl;
            
            urgentRequest->status = "WAITING";  
            waitingRequests->add(urgentRequest);
            updateRequestStatusInFile(urgentRequest->requestID, "WAITING");
            updateRequestStatusInBST(urgentRequest->requestID, "WAITING");
            return;
        }
        
        
        if (distance < minDistance && station->hasAvailableVolunteerWithRole(urgentRequest->requiredRole)) {
            minDistance = distance;
            assignedStation = station;
        }
    }
    
    
    if (!assignedStation) {
        cout << endl << "========================================" << endl;
        cout << "*** NO STATION WITH REQUIRED ROLE AVAILABLE ***" << endl;
        cout << "Required Role: " << urgentRequest->requiredRole << endl;
        cout << "Moving to waiting list..." << endl;
        cout << "========================================" << endl;
        
        urgentRequest->status = "WAITING";      
        waitingRequests->add(urgentRequest);     
        
        updateRequestStatusInFile(urgentRequest->requestID, "WAITING");  
        updateRequestStatusInBST(urgentRequest->requestID, "WAITING");   
        return;
    }
    
    
    Volunteer* vol = assignedStation->assignVolunteerWithRole(urgentRequest->requiredRole);
    
    if (assignedStation && vol) {
        vol->assignMission(urgentRequest->requestID);  

        
        urgentRequest->assignedStation = assignedStation->getName();
        urgentRequest->status = "ASSIGNED";     
        urgentRequest->assignedVolunteerID = vol->badgeID;  

        completedMissions->add(urgentRequest);  
        updateRequestStatusInFile(urgentRequest->requestID, "ASSIGNED");  
        updateRequestInBST(urgentRequest);                                 

        assignedStation->incrementMissions();   
        
        
        assignedStation->saveVolunteer(vol);
        
        
        cout << endl << "========================================" << endl;
        cout << "*** MISSION ASSIGNED ***" << endl;
        cout << "========================================" << endl;
        cout << "Station: " << assignedStation->getName() << endl;
        cout << "Volunteer: " << vol->name << " (Badge #" << vol->badgeID << ")" << endl;
        cout << "Role: " << vol->role << endl;
        if(minDistance==0){
        minDistance=2;
        }
         cout << "Distance: " << minDistance << " km" << endl;

        cout << "========================================" << endl;
    }
}



bool HeadOffice::completeMission(int missionID) {
    SOS* mission = nullptr;
    for (int i = 0; i < completedMissions->getSize(); i++) {
        if (completedMissions->get(i)->requestID == missionID) {
            mission = completedMissions->get(i);
            break;
        }
    }
    
    if (!mission) return false;

    mission->status = "COMPLETED";
    updateRequestStatusInFile(missionID, "COMPLETED");
    updateRequestInBST(mission);  

    return true;
}

void HeadOffice::updateMissionResources(int missionID, string resourcesUsed) {
    
    for (int i = 0; i < completedMissions->getSize(); i++) {
        if (completedMissions->get(i)->requestID == missionID) {
            completedMissions->get(i)->requiredResource = resourcesUsed;
            break;
        }
    }
}

void HeadOffice::updateMissionStatus(int missionID, const string& newStatus) {
    
    for (int i = 0; i < completedMissions->getSize(); i++) {
        if (completedMissions->get(i)->requestID == missionID) {
            completedMissions->get(i)->status = newStatus;
            break;
        }
    }
    
    
    updateRequestStatusInFile(missionID, newStatus);
}


DynamicArray<SOS*>* HeadOffice::getVolunteerMissions(int badgeID) {
    DynamicArray<SOS*>* missions = new DynamicArray<SOS*>(20);
    
    
    ifstream file("Data/requests.json");
    if (file.is_open()) {
        json j;
        file >> j;
        file.close();
        
        if (j.contains("requests")) {
            for (auto& req : j["requests"]) {
                
                if (req.contains("assignedVolunteerID") && req["assignedVolunteerID"] == badgeID) {
                    SOS* mission = new SOS();
                    mission->requestID = req["requestID"];
                    mission->severity = req["severity"];
                    mission->locationID = req["locationID"];
                    mission->status = req["status"];
                    mission->requiredRole = req["requiredRole"];
                    mission->assignedVolunteerID = req["assignedVolunteerID"];
                    
                    if (req.contains("buildingAddress")) {
                        mission->buildingAddress = req["buildingAddress"];
                        mission->description = req["buildingAddress"];
                    }
                    if (req.contains("assignedStation")) {
                        mission->assignedStation = req["assignedStation"];
                    }
                    if (req.contains("requiredResource")) {
                        mission->requiredResource = req["requiredResource"];
                    }
                    
                    missions->add(mission);
                }
            }
        }
    }
    
    return missions;
}

void HeadOffice::displayPendingQueue() {
    cout << endl << "========================================" << endl;
    cout << "      PENDING EMERGENCY QUEUE" << endl;
    cout << "========================================" << endl;
    triageQueue->display();
}


void HeadOffice::displayCityMap() {
    cout << endl << "========================================" << endl;
    cout << "          CITY NETWORK MAP" << endl;
    cout << "========================================" << endl;
    if (cityMap) {
        cityMap->display();
    }
}

void HeadOffice::displayStatistics() {
    
    recomputeStatistics();

    cout << endl << "========================================" << endl;
    cout << "      SYSTEM STATISTICS" << endl;
    cout << "========================================" << endl;
    cout << "Total Requests : " << totalRequests << endl;
    cout << "Pending        : " << pendingRequests << endl;
    cout << "Assigned       : " << assignedRequests << endl;
    cout << "Completed      : " << totalCompleted << endl;
}

void HeadOffice::viewWaitingRequests() {
    cout << endl << "========================================" << endl;
    cout << "   WAITING REQUESTS (NO RESOURCES)" << endl;
    cout << "========================================" << endl;

    if (waitingRequests->getSize() == 0) {
        cout << "No requests are waiting for resources." << endl;
        return;
    }

    for (int i = 0; i < waitingRequests->getSize(); i++) {
        SOS* req = waitingRequests->get(i);
        cout << i + 1 << ". Request #" << req->requestID
             << " | Severity: " << req->severity
             << " | LocationID: " << req->locationID
             << " | Role Needed: " 
             << (req->requiredRole.empty() ? "-" : req->requiredRole)
             << " | Status: " << req->status << endl;
        cout << "   Description: " << req->description << endl;
    }
}


bool compareBySeverity(SOS* m1, SOS* m2) {
    return m1->severity > m2->severity;
}


int getSeverityKey(SOS* mission) {
    return mission->severity;
}


void HeadOffice::viewAnalytics() {
    cout << endl << "========================================" << endl;
    cout << "      ANALYTICS DASHBOARD" << endl;
    cout << "========================================" << endl;
    cout << endl << "Select Sorting Algorithm:" << endl;
    cout << "1. Bubble Sort      - Time Complexity O(n²)" << endl;
    cout << "2. Counting Sort    - Time Complexity O(n)" << endl;
    cout << "3. Merge Sort       - Time Complexity O(log n)" << endl;
    cout << "========================================" << endl;
    cout << "Choice: ";
    
    int sortChoice;
    cin >> sortChoice;

    
    if (completedMissions->getSize() == 0) {
        cout << endl << "No completed missions yet." << endl;
    } else {
        int size = completedMissions->getSize();
        SOS** missionArray = new SOS*[size];
        int c = 0;

        for (int i = 0; i < size; i++) {
            SOS* m = completedMissions->get(i);
            if (m->status == "COMPLETED") {
                missionArray[c++] = m;
            }
        }

        if (c > 0) {
            
            if (sortChoice == 1) {
                
                BubbleSort<SOS*>::sort(missionArray, c, compareBySeverity);
                cout << endl << "Completed Missions (Sorted by Severity using Bubble Sort - O(n²)):" << endl;
            } else if (sortChoice == 2) {
                
                
                int maxSeverity = 0;
                for (int i = 0; i < c; i++) {
                    if (missionArray[i]->severity > maxSeverity) {
                        maxSeverity = missionArray[i]->severity;
                    }
                }
                CountingSort<SOS*>::sortDescending(missionArray, c, getSeverityKey, maxSeverity);
                cout << endl << "Completed Missions (Sorted by Severity using Counting Sort - O(n)):" << endl;
            } else {
                
                MergeSort<SOS*>::sort(missionArray, c, compareBySeverity);
                cout << endl << "Completed Missions (Sorted by Severity using Merge Sort - O(log n)):" << endl;
            }
            
            for (int i = 0; i < c; i++) {
                string stationName = (missionArray[i]->assignedStation.empty() || missionArray[i]->assignedStation == "None") 
                                    ? "Unassigned" 
                                    : missionArray[i]->assignedStation;
                cout << i + 1 << ". Mission #" << missionArray[i]->requestID
                     << " | Severity: " << missionArray[i]->severity
                     << " | Station: " << stationName << endl;
            }
        } else {
            cout << endl << "No completed missions yet." << endl;
        }

        delete[] missionArray;
    }

    
    showAssignedAnalytics();

    
    showPendingAnalytics();
}

void HeadOffice::showPendingAnalytics() {
    ifstream file("Data/requests.json");
    if (!file.is_open()) {
        cout << endl << "No pending requests file found." << endl;
        return;
    }
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("requests")) {
        cout << endl << "No pending requests." << endl;
        return;
    }
    
    DynamicArray<SOS*> pendingList(50);
    
    for (auto& req : j["requests"]) {
        string status = req["status"];
        
        if (status == "PENDING") {
            SOS* r = new SOS();
            r->requestID = req["requestID"];
            r->severity = req["severity"];
            r->locationID = req["locationID"];
            r->status = status;
            r->description = req.contains("buildingAddress") ? req["buildingAddress"].get<string>() : "";
            pendingList.add(r);
        }
    }
    
    if (pendingList.getSize() == 0) {
        cout << endl << "No pending requests." << endl;
        return;
    }
    
    int n = pendingList.getSize();
    SOS** arr = new SOS*[n];
    for (int i = 0; i < n; i++) {
        arr[i] = pendingList.get(i);
    }
    
    MergeSort<SOS*>::sort(arr, n, compareBySeverity);
    
    cout << endl << "Pending Requests (Sorted by Severity):" << endl;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". Request #" << arr[i]->requestID
             << " | Severity: " << arr[i]->severity
             << " | Status: " << arr[i]->status
             << " | LocationID: " << arr[i]->locationID << endl;
        cout << "   Address: " << arr[i]->description << endl;
    }
    
    for (int i = 0; i < n; i++) {
        delete arr[i];
    }
    delete[] arr;
}

void HeadOffice::showAssignedAnalytics() {
    ifstream file("Data/requests.json");
    if (!file.is_open()) {
        cout << endl << "No assigned requests file found." << endl;
        return;
    }
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("requests")) {
        cout << endl << "No assigned requests." << endl;
        return;
    }
    
    DynamicArray<SOS*> assignedList(50);
    
    for (auto& req : j["requests"]) {
        string status = req["status"];
        
        if (status == "ASSIGNED") {
            SOS* r = new SOS();
            r->requestID = req["requestID"];
            r->severity = req["severity"];
            r->locationID = req["locationID"];
            r->status = status;
            r->description = req.contains("description") ? req["description"].get<string>() : "";
            r->requiredRole = req.contains("requiredRole") ? req["requiredRole"].get<string>() : "";
            assignedList.add(r);
        }
    }
    
    if (assignedList.getSize() == 0) {
        cout << endl << "No assigned (in-progress) requests." << endl;
        return;
    }
    
    int n = assignedList.getSize();
    SOS** arr = new SOS*[n];
    for (int i = 0; i < n; i++) {
        arr[i] = assignedList.get(i);
    }
    
    MergeSort<SOS*>::sort(arr, n, compareBySeverity);
    
    cout << endl << "Assigned Requests (Sorted by Severity):" << endl;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". Request #" << arr[i]->requestID
             << " | Severity: " << arr[i]->severity
             << " | Status: " << arr[i]->status
             << " | LocationID: " << arr[i]->locationID
             << " | Role: " << arr[i]->requiredRole << endl;
        cout << "   Description: " << arr[i]->description << endl;
    }
    
    for (int i = 0; i < n; i++) {
        delete arr[i];
    }
    delete[] arr;
}

void HeadOffice::viewStationsSummary() {
    cout << endl << "========================================" << endl;
    cout << "          STATIONS OVERVIEW" << endl;
    cout << "========================================" << endl;

    if (stations->getSize() == 0) {
        cout << "No stations registered in the system." << endl;
        return;
    }

    cout << "Total Stations: " << stations->getSize() << endl << endl;

    for (int i = 0; i < stations->getSize(); i++) {
        Station* st = stations->get(i);

        cout << i + 1 << ". Station: " << st->getName() << endl;
        cout << "   Location (Zone ID): " << st->getNodeID() << endl;
        cout << "   Station ID        : " << st->getID() << endl;
        cout << "----------------------------------------" << endl;
    }
}

void HeadOffice::removeZone() {
    cout << endl << "========================================" << endl;
    cout << "           REMOVE ZONE" << endl;
    cout << "========================================" << endl;
    
    cityMap->display();
    
    int zoneID;
    cout << "\nEnter Zone ID to remove: ";
    cin >> zoneID;
    cin.ignore();
    
    if (zoneID < 0 || zoneID >= cityMap->getVertexCount()) {
        cout << endl << "Invalid Zone ID!" << endl;
        return;
    }
    
    for (int i = 0; i < stations->getSize(); i++) {
        Station* st = stations->get(i);
        if (st->getNodeID() == zoneID) {
            cout << endl << "Cannot remove zone! Station '" << st->getName() 
                 << "' is located in this zone." << endl;
            return;
        }
    }
    
    if (cityMap->removeVertex(zoneID)) {
        cityMap->saveToJSON("Data/city_map.json");
        cout << endl << "Zone " << zoneID << " successfully removed and map saved!" << endl;
    } else {
        cout << endl << "Failed to remove zone!" << endl;
    }
}


void HeadOffice::removeRoad() {
    cout << endl << "--- REMOVE ROAD ---" << endl;
    displayCityMap();
    
    int src, dest;
    
    cout << endl << "Source Zone ID: ";
    cin >> src;
    cout << "Destination Zone ID: ";
    cin >> dest;
    
    
    if (src < 0 || src >= cityMap->getVertexCount() || 
        dest < 0 || dest >= cityMap->getVertexCount()) {
        cout << endl << "Invalid Zone IDs!" << endl;
        return;
    }
    
    
    if (cityMap->getNodeName(src) == "[REMOVED]" || 
        cityMap->getNodeName(dest) == "[REMOVED]") {
        cout << endl << "Cannot remove road! Zone does not exist." << endl;
        return;
    }
    
    
    bool forwardExists = cityMap->edgeExists(src, dest);
    bool reverseExists = cityMap->edgeExists(dest, src);
    
    if (!forwardExists && !reverseExists) {
        cout << endl << "No road exists between these zones!" << endl;
        return;
    }
    
    if (forwardExists && reverseExists) {
        char bidirectional;
        cout << endl << "Both directions exist!" << endl;
        cout << "Remove both directions? (y/n): ";
        cin >> bidirectional;
        
        if (bidirectional == 'y' || bidirectional == 'Y') {
            cityMap->removeEdge(src, dest);
            cityMap->removeEdge(dest, src);
            cout << endl << "Road removed in both directions!" << endl;
        } else {
            cityMap->removeEdge(src, dest);
            cout << endl << "Road removed: " << src << " -> " << dest << " only!" << endl;
        }
    }
    else if (forwardExists) {
        cityMap->removeEdge(src, dest);
        cout << endl << "Road removed: " << src << " -> " << dest << endl;
    }
    else if (reverseExists) {
        cout << endl << "Road exists only in reverse: " << dest << " -> " << src << endl;
        char confirm;
        cout << "Remove it? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            cityMap->removeEdge(dest, src);
            cout << endl << "Road removed: " << dest << " -> " << src << endl;
        } else {
            cout << endl << "Operation cancelled." << endl;
            return;
        }
    }
    
    saveCityMap();
}


void HeadOffice::saveLogs() {
    json j;
    j["missions"] = json::array();
    
    for (int i = 0; i < completedMissions->getSize(); i++) {
        SOS* mission = completedMissions->get(i);
        
        json m;
        m["requestID"] = mission->requestID;
        m["severity"] = mission->severity;
        m["locationID"] = mission->locationID;
        m["status"] = mission->status;
        m["station"] = mission->assignedStation;
        m["volunteer"] = mission->assignedVolunteerID;
        
        j["missions"].push_back(m);
    }
    
    ofstream file("Data/logs.json");
    if (file.is_open()) {
        file << j.dump(2);
        file.close();
        cout << "[OK] Logs saved to Data/logs.json" << endl;
    }
}

bool HeadOffice::loadLogs(string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) return false;
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("missions")) return false;
    
    int maxRequestID = 1000;
    
    for (auto& m : j["missions"]) {
        SOS* mission = new SOS();
        mission->requestID = m["requestID"];
        mission->severity = m["severity"];
        mission->locationID = m["locationID"];
        mission->status = m["status"];
        mission->assignedStation = m.contains("station") ? m["station"].get<string>() : "None";
        mission->assignedVolunteerID = m.contains("volunteer") ? m["volunteer"].get<int>() : 0;
        
        if (mission->requestID > maxRequestID) {
            maxRequestID = mission->requestID;
        }
        
        completedMissions->add(mission);
        totalCompleted++;
    }
    
    nextRequestID = maxRequestID + 1;
    return true;
}

void HeadOffice::recomputeStatistics() {
    totalRequests = 0;
    totalCompleted = 0;
    pendingRequests = 0;
    assignedRequests = 0;
    
    ifstream file("Data/requests.json");
    if (!file.is_open()) return;
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("requests")) return;
    
    for (auto& req : j["requests"]) {
        totalRequests++;
        
        string status = req["status"];
        
        if (status == "PENDING" || status == "WAITING") {
            pendingRequests++;
        } else if (status == "ASSIGNED") {
            assignedRequests++;
        } else if (status == "COMPLETED") {
            totalCompleted++;
        }
    }
}

void HeadOffice::loadPendingRequestsFromFile() {
    ifstream file("Data/requests.json");
    if (!file.is_open()) return;
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("requests")) return;
    
    for (auto& req : j["requests"]) {
        SOS* r = new SOS();
        r->requestID = req["requestID"];
        r->severity = req["severity"];
        r->originalSeverity = req["severity"];
        r->locationID = req["locationID"];
        r->status = req["status"];
        r->description = req.contains("buildingAddress") ? req["buildingAddress"] : "";
        r->requiredRole = req["requiredRole"];
        
        if (r->status == "PENDING") {
            triageQueue->insert(r);
        } else if (r->status == "WAITING") {
            waitingRequests->add(r);
        } else {
            delete r;
        }
    }
}

void HeadOffice::loadRequestsToTree() {
    delete requestTree;
    requestTree = new BST<SOS>();
    
    ifstream file("Data/requests.json");
    if (!file.is_open()) return;
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("requests")) return;
    
    for (auto& req : j["requests"]) {
        SOS r;
        r.requestID = req["requestID"];
        r.severity = req["severity"];
        r.locationID = req["locationID"];
        r.status = req["status"];
        r.requiredRole = req["requiredRole"];
        
        
        if (req.contains("buildingAddress")) {
            r.buildingAddress = req["buildingAddress"];
            r.description = req["buildingAddress"];
        }
        
        requestTree->insert(r);
    }
}


void HeadOffice::searchRequestByID(int requestID) {
    
    ifstream file("Data/requests.json");
    if (!file.is_open()) {
        cout << endl << "No request found with ID #" << requestID << endl;
        return;
    }
    
    json j;
    try {
        file >> j;
    } catch (...) {
        file.close();
        cout << endl << "No request found with ID #" << requestID << endl;
        return;
    }
    file.close();
    
    if (!j.contains("requests")) {
        cout << endl << "No request found with ID #" << requestID << endl;
        return;
    }
    
    
    SOS* foundRequest = nullptr;
    for (auto& req : j["requests"]) {
        if (req["requestID"] == requestID) {
            foundRequest = new SOS();
            foundRequest->requestID = req["requestID"];
            foundRequest->severity = req["severity"];
            foundRequest->locationID = req["locationID"];
            foundRequest->status = req["status"];
            foundRequest->requiredRole = req["requiredRole"];
            
            if (req.contains("buildingAddress")) {
                foundRequest->buildingAddress = req["buildingAddress"];
            }
            if (req.contains("assignedVolunteerID")) {
                foundRequest->assignedVolunteerID = req["assignedVolunteerID"];
            }
            if (req.contains("assignedStation")) {
                foundRequest->assignedStation = req["assignedStation"];
            }
            if (req.contains("requiredResource")) {
                foundRequest->requiredResource = req["requiredResource"];
            }
            break;
        }
    }
    
    if (!foundRequest) {
        cout << endl << "No request found with ID #" << requestID << endl;
        return;
    }

    
    cout << endl << "========================================" << endl;
    cout << "        REQUEST TRACKING" << endl;
    cout << "========================================" << endl;
    cout << "Request ID   : " << foundRequest->requestID << endl;
    cout << "Severity     : " << foundRequest->severity << endl;
    cout << "Location ID  : " << foundRequest->locationID << endl;
    cout << "Address      : " << foundRequest->buildingAddress << endl;
    cout << "Status       : " << foundRequest->status << endl;
    cout << "Role Needed  : " << (foundRequest->requiredRole.empty() ? "-" : foundRequest->requiredRole) << endl;
    
    
    if (foundRequest->status == "ASSIGNED" || foundRequest->status == "IN_PROGRESS" || foundRequest->status == "COMPLETED") {
        cout << "----------------------------------------" << endl;
        cout << "ASSIGNMENT DETAILS" << endl;
        cout << "Assigned Volunteer : " << foundRequest->assignedVolunteerID << endl;
        cout << "Assigned Station   : " << foundRequest->assignedStation << endl;
        cout << "Resource Used      : " << (foundRequest->requiredResource.empty() ? "-" : foundRequest->requiredResource) << endl;
    }
    
    cout << "========================================" << endl;
    delete foundRequest;
}

void HeadOffice::restoreVolunteerAssignments() {
    ifstream file("Data/logs.json");
    if (!file.is_open()) return;
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("missions")) return;
    
    for (auto& m : j["missions"]) {
        string status = m["status"];
        
        if (status != "ASSIGNED" && status != "IN_PROGRESS") continue;
        
        int requestID = m["requestID"];
        string stationName = m["station"];
        int volunteerID = m["volunteer"];
        
        Station* st = nullptr;
        for (int i = 0; i < stations->getSize(); i++) {
            if (stations->get(i)->getName() == stationName) {
                st = stations->get(i);
                break;
            }
        }
        if (!st) continue;
        
        Volunteer* vol = st->searchVolunteer(volunteerID);
        if (!vol) continue;
        
        vol->currentMissionID = requestID;
        vol->status = "ASSIGNED";
    }
}


void HeadOffice::tryPromoteWaitingRequests() {
    int i = 0;
    while (i < waitingRequests->getSize()) {
        SOS* req = waitingRequests->get(i);     
        bool canServe = false;

        
        for (int s = 0; s < stations->getSize(); s++) {
            Station* st = stations->get(s);
            if (st->hasAvailableVolunteerWithRole(req->requiredRole)) {
                canServe = true;                
                break;
            }
        }

        if (canServe) {
            
            req->originalSeverity = req->severity;  
            req->severity = 10;                     

            triageQueue->insert(req);               
            
            
            for (int j = i; j < waitingRequests->getSize() - 1; j++)
                waitingRequests->set(j, waitingRequests->get(j + 1));
            waitingRequests->removeLast();          
            
        } else {
            i++;                                    
        }
    }
}

void HeadOffice::updateRequestStatusInFile(int requestID, const string& newStatus) {
    ifstream inFile("Data/requests.json");
    if (!inFile.is_open()) return;
    
    json j;
    try {
        inFile >> j;
    } catch (...) {
        inFile.close();
        return;
    }
    inFile.close();
    
    if (!j.contains("requests")) return;
    
    
    SOS* sourceReq = nullptr;
    for (int i = 0; i < completedMissions->getSize(); i++) {
        if (completedMissions->get(i)->requestID == requestID) {
            sourceReq = completedMissions->get(i);
            break;
        }
    }
    
    
    for (auto& jreq : j["requests"]) {
        if (jreq["requestID"] == requestID) {
            jreq["status"] = newStatus;
            
            
            if (sourceReq) {
                if (sourceReq->assignedVolunteerID != 0) {
                    jreq["assignedVolunteerID"] = sourceReq->assignedVolunteerID;
                }
                if (!sourceReq->assignedStation.empty()) {
                    jreq["assignedStation"] = sourceReq->assignedStation;
                }
                if (!sourceReq->requiredResource.empty()) {
                    jreq["requiredResource"] = sourceReq->requiredResource;
                }
            }
            break;
        }
    }
    
    ofstream outFile("Data/requests.json");
    if (outFile.is_open()) {
        outFile << j.dump(2);
        outFile.close();
    }
}

Graph* HeadOffice::getCityMap() {
    return cityMap;
}

int HeadOffice::getStationCount() {
    return stations->getSize();
}

Station* HeadOffice::getStation(int index) {
    return stations->get(index);
}

void HeadOffice::setNextRequestID(int id) {
    if (id > nextRequestID) {
        nextRequestID = id;
    }
}

void HeadOffice::showMenu() {
    int choice;

    while (true) {
        cout << endl << "========================================" << endl;
        cout << "           HEAD OFFICE MENU" << endl;
        cout << "========================================" << endl;
        cout << "  HANDLE EMERGENCIES" << endl;
        cout << "----------------------------------------" << endl;
        cout << "1. Process Next Emergency" << endl;
        cout << "2. View Pending Queue" << endl;
        cout << "3. View Waiting Requests" << endl;
        cout << endl;
        cout << "  CITY MAP & ROUTES" << endl;
        cout << "----------------------------------------" << endl;
        cout << "4. Add New Zone" << endl;
        cout << "5. Add New Road" << endl;
        cout << "6. Remove Zone" << endl;
        cout << "7. Remove Road" << endl;
        cout << "8. View Shortest Path" << endl;
        cout << "9. View City Map" << endl;
        cout << endl;
        cout << "  ANALYTICS & SYSTEM" << endl;
        cout << "----------------------------------------" << endl;
        cout << "10. View Statistics" << endl;
        cout << "11. View Analytics" << endl;
        cout << "12. Track Request by ID" << endl;
        cout << "13. View Stations Summary" << endl;
        cout << "14. Save Logs" << endl;
        cout << "15. Logout" << endl;
        cout << "========================================" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            processNextEmergency();
        } else if (choice == 2) {
            triageQueue->display();
        } else if (choice == 3) {
            viewWaitingRequests();
        } else if (choice == 4) {
            addNewZone();
        } else if (choice == 5) {
            addNewRoad();
        } else if (choice == 6) {
            removeZone();
        } else if (choice == 7) {
            removeRoad();
        } else if (choice == 8) {
            int src, dst;
            cout << "Source Zone ID: ";
            cin >> src;
            cout << "Destination Zone ID: ";
            cin >> dst;
            cityMap->displayShortestPath(src, dst);
        } else if (choice == 9) {
            cityMap->display();
        } else if (choice == 10) {
            displayStatistics();
        } else if (choice == 11) {
            viewAnalytics();
        } else if (choice == 12) {
            int rid;
            cout << "Enter Request ID to track: ";
            cin >> rid;
            searchRequestByID(rid);
        } else if (choice == 13) {
            viewStationsSummary();
        } else if (choice == 14) {
            saveLogs();
        } else if (choice == 15) {
            break;
        }

        cout << endl << "Press Enter...";
        cin.ignore();
        cin.get();
    }
}

void HeadOffice::updateRequestStatusInBST(int requestID, const string& newStatus) {
    
    SOS searchKey;
    searchKey.requestID = requestID;
    
    
    SOS* foundRequest = requestTree->search(searchKey);
    if (foundRequest) {
        
        foundRequest->status = newStatus;
    }
}

void HeadOffice::updateRequestInBST(SOS* sourceRequest) {
    if (!sourceRequest) return;
    
    
    SOS searchKey;
    searchKey.requestID = sourceRequest->requestID;
    
    
    SOS* foundRequest = requestTree->search(searchKey);
    if (foundRequest) {
        
        foundRequest->severity = sourceRequest->severity;
        foundRequest->status = sourceRequest->status;
        foundRequest->assignedVolunteerID = sourceRequest->assignedVolunteerID;
        foundRequest->assignedStation = sourceRequest->assignedStation;
        foundRequest->requiredResource = sourceRequest->requiredResource;
    }
}
