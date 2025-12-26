#ifndef SOS_STRUCT_H
#define SOS_STRUCT_H

#include <string>

using namespace std;

struct SOS {
    int requestID;             
    int severity;              
    int originalSeverity;       
    int locationID;             
    int assignedVolunteerID;    
    string status;             
    string description;       
    string buildingAddress;    
    string assignedStation;    
    string requiredResource;   
    string requiredRole;  
    
    SOS() {
        requestID = 0;
        severity = 0;
        originalSeverity = 0;
        locationID = 0;
        assignedVolunteerID = 0;
        status = "PENDING";
        description = "";
        buildingAddress = "";
        assignedStation = "None";
        requiredResource = "";
        requiredRole = "";
    }
    
    
    bool operator<(const SOS& other) const {
        return requestID < other.requestID;
    }
    
    bool operator>(const SOS& other) const {
        return requestID > other.requestID;
    }
    
    bool operator==(const SOS& other) const {
        return requestID == other.requestID;
    }
};

#endif
