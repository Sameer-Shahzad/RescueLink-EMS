#include "Public.h"
#include "../HeadOffice/HeadOffice.h"
#include "../HeadOffice/SeverityCalculator/SeverityCalculator.h"
#include "../nlohmann/json.hpp"
using namespace std;
using json = nlohmann::json;


PublicPortal::PublicPortal() {
    hq = HeadOffice::getInstance();
}


void PublicPortal::reportEmergency() {
    cout << endl << "========================================" << endl;
    cout << "REPORT EMERGENCY" << endl;
    cout << "========================================" << endl;
    
    viewZones();
    
    int locationID;                            
    string locationDetail;                     
    string requiredRole;                     
    
    cout << endl << "Enter Location (Zone ID): ";
    cin >> locationID;
    
    
    if (locationID < 0 || locationID >= hq->getCityMap()->getVertexCount()) {
        cout << endl << "Invalid location!" << endl;
        return;
    }
    
    cout << "Location: " << hq->getCityMap()->getNodeName(locationID) << endl;
    
    int severity = SeverityCalculator::getSeverityInputWithRole(requiredRole);

    
    cin.ignore(); 
    while (true) {
        cout << endl << "=== LOCATION DETAIL ===" << endl;
        cout << "Building Address/Home Number/Street No/Nearest Location Address (required): ";
        getline(cin, locationDetail);

        if (!locationDetail.empty()) {
            break; 
        }
        cout << "Address is required. Please enter a valid address." << endl;
    }

    int requestID = hq->createEmergency(locationID, locationDetail, requiredRole, severity); 
    
    json j;
    ifstream inFile("Data/public_requests.json");
    
    if (inFile.is_open()) {
        inFile >> j;
        inFile.close();
    } else {
        j["public_requests"] = json::array();  
    }
    
    json pubReq;
    pubReq["requestID"] = requestID;            
    pubReq["locationID"] = locationID;          
    pubReq["buildingAddress"] = locationDetail; 
    pubReq["requiredRole"] = requiredRole;     
    
    j["public_requests"].push_back(pubReq);
    
    ofstream outFile("Data/public_requests.json");
    if (outFile.is_open()) {
        outFile << j.dump(2);               
        outFile.close(); 
    }
}


void PublicPortal::viewZones() {
    cout << endl;
    for (int i = 1; i < hq->getCityMap()->getVertexCount(); i++) {
        string zoneName = hq->getCityMap()->getNodeName(i);
        if (zoneName != "[REMOVED]") {
            cout << i << ". " << zoneName << endl;
        }
    }
}


void PublicPortal::showMenu() {
    int choice;                                
    

    while (true) {
        cout << endl << "========================================" << endl;
        cout << "         PUBLIC EMERGENCY PORTAL" << endl;
        cout << "========================================" << endl;
        cout << "1. Report Emergency" << endl;
        cout << "2. View Zones" << endl;
        cout << "3. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Choice: ";
        cin >> choice;
        
        if (choice == 1) {
            reportEmergency();                  
        } else if (choice == 2) {
            viewZones();                       
        } else if (choice == 3) {
            break;                            
        }
        
        cout << endl << "Press Enter...";
        cin.ignore();                          
        cin.get();                              
    }
}
