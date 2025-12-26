#ifndef HEADOFFICE_H
#define HEADOFFICE_H

#include "../Public/SOS.struct.h"
#include "../Volunteer/Volunteer.struct.h"
#include "../Station/Resource.struct.h"
#include "../DataStructures/Graph/Graph.h"
#include "../DataStructures/PriorityQueue/PriorityQueue.h"
#include "../DataStructures/DynamicArray/DynamicArray.h"
#include "../DataStructures/BST/BST.h"
#include "../DataStructures/Sorting/MergeSort/MergeSort.h"
#include "../DataStructures/Sorting/BubbleSort/BubbleSort.h"
#include "../DataStructures/Sorting/CountingSort/CountingSort.h"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;


class Station;
class HeadOffice {
private:
    static HeadOffice* instance;                
    
    Graph* cityMap;                             
    PriorityQueue* triageQueue;                 
    DynamicArray<Station*>* stations;           
    DynamicArray<SOS*>* completedMissions;      
    DynamicArray<SOS*>* waitingRequests;        
    
    int nextRequestID;                          
    int totalRequests;                          
    int totalCompleted;                         
    int totalRejected;                          
    int pendingRequests;                        
    int assignedRequests;                       
    string currentRequiredRole;                 
     
    BST<SOS>* requestTree;                      
    
    void appendRequestToJSON(SOS* request);
    
    
    void updateRequestStatusInBST(int requestID, const string& newStatus);
    
    void updateRequestInBST(SOS* sourceRequest);
    
    
    HeadOffice();
    
    
    void updateRequestStatusInFile(int requestID, const string& newStatus);
    
public:
    
    static HeadOffice* getInstance();
    ~HeadOffice();
    
    bool loadCityMap(string filename);
    
    void addStation(Station* station);
    
    
    
    void addNewZone();
    
    void addNewRoad();
    
    void removeZone();
    
    void removeRoad();
    
    void viewShortestPath();
    
    void saveCityMap();
    
    
    
    
    int createEmergency(int locationID, string buildingAddress, string requiredRole, int severity);
    
    void processNextEmergency();
    
    string determineRequiredRoleFromMenu();

    
    
    bool completeMission(int missionID);
    
    DynamicArray<SOS*>* getVolunteerMissions(int badgeID);
    
    
    
    void displayPendingQueue();
    
    void displayCityMap();
    
    void displayStatistics();
    
    void viewWaitingRequests();
    
    
    
    void viewAnalytics();
    
    void showPendingAnalytics();
    
    void showAssignedAnalytics();
    
    void viewStationsSummary();
    
    
    
    void saveLogs();
    
    bool loadLogs(string filename);
    
    void loadRequestsToTree();
    
    void searchRequestByID(int requestID);
    
    void recomputeStatistics();
    
    void loadPendingRequestsFromFile();
    
    void restoreVolunteerAssignments();
    
    
    
    void tryPromoteWaitingRequests();
    
    
    void updateMissionResources(int missionID, string resourcesUsed);
    
    
    void updateMissionStatus(int missionID, const string& newStatus);
    
    
    Graph* getCityMap();
    
    int getStationCount();
    
    Station* getStation(int index);
    
    void setNextRequestID(int id);
    
    
    void showMenu();
};


#endif
