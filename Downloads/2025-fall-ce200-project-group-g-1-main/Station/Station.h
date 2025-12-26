#ifndef STATION_H
#define STATION_H

#include "Resource.struct.h"
#include "../Volunteer/Volunteer.struct.h"
#include "../Public/SOS.struct.h"
#include "../DataStructures/BST/BST.h"
#include "../DataStructures/DynamicArray/DynamicArray.h"
#include "../DataStructures/MinHeap/MinHeap.h"
#include <iostream>

using namespace std;


class HeadOffice;


class Station {
private:
    
    int stationID;                          
    int nodeID;                             
    int totalMissions;                      
    int missionsRejected;                   
    int nextBadgeID;                        
    string name;                            
    
    
    DynamicArray<Volunteer*>* volunteers;   
    DynamicArray<Resource*>* inventory;     
    
public:
    
    Station(int id, string stationName, int location);
    ~Station();
    
    void addVolunteer(Volunteer* vol);
    
    Volunteer* searchVolunteer(int badgeID);
   
    Volunteer* assignVolunteer();
    
    bool hasAvailableVolunteer();
    

    bool hasAvailableVolunteerWithRole(string role);
    
    
    Volunteer* assignVolunteerWithRole(string role);
    
    
    bool badgeIDExists(int badgeID);
    
    void saveVolunteer(Volunteer* vol);
    
    
    void removeVolunteer();
    
    
    string selectRole();
    
    void addResource();
    
    void updateResource();

    void searchResource();
    
    
    Resource* getResource(string name);
    
    
    bool checkResource(string name);

    DynamicArray<Resource*>* getAllResources();
    
    
    void displayResourcesMenu();
    

    void showAllAvailableResources();
    
    
    void useResource(string name, int quantity);
    
    
    void restoreResource(string name, int quantity);
    

    bool loadInventory(string filename);
    
    
    void saveInventory();
    
    
    void viewAnalytics(HeadOffice* hq);
    
    
    void displayStatus();
    
    
    
    int getID();
    
    
    int getNodeID();
    
    
    string getName();
    
    
    void setNextBadgeID(int id);
    
    
    void incrementMissions();
    
   
    void incrementRejections();
    
    void showMenu();
  
};

#endif
