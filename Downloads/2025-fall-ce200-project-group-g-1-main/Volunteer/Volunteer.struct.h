#ifndef VOLUNTEER_STRUCT_H
#define VOLUNTEER_STRUCT_H

#include <string>

using namespace std;


struct Volunteer {
    int badgeID;                
    int fatigue;                
    int missionsCompleted;     
    int currentMissionID;       
    string name;               
    string role;                
    string status;             
    string selectedResource;   
    
    Volunteer() {
        badgeID = 0;
        fatigue = 0;
        missionsCompleted = 0;
        currentMissionID = 0;
        name = "";
        role = "";
        status = "IDLE";
        selectedResource = "";
    }
    
    
    bool isAvailable() {
        return (fatigue < 90 && status == "IDLE");
    }
    
    
    void increaseFatigue(int amount) {
        fatigue += amount;
        if (fatigue > 100) {
            fatigue = 100;
        }
    }
    
    
    void decreaseFatigue(int amount) {
        fatigue -= amount;
        if (fatigue < 0) {
            fatigue = 0;
        }
    }
    
    
    void assignMission(int missionID) {
        currentMissionID = missionID;
        status = "ASSIGNED";
    }
    
    
    void completeMission() {
        currentMissionID = 0;
        missionsCompleted++;
        increaseFatigue(20);
        status = "IDLE";
        selectedResource = "";
    }
};

#endif
