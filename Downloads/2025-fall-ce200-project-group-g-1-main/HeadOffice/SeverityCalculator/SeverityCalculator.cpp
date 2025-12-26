#include "SeverityCalculator.h"
#include <algorithm>

using namespace std;


string SeverityCalculator::toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}


int SeverityCalculator::analyzeDescription(string desc) {
    int score = 3;                              
    string text = toLowerCase(desc);            
    
    
    if (text.find("blast") != string::npos) score = 10;
    else if (text.find("collapse") != string::npos) score = 10;
    else if (text.find("terror") != string::npos) score = 10;
    else if (text.find("explosion") != string::npos) score = 10;
    
    
    if (text.find("fire") != string::npos) score = max(score, 8);        
    if (text.find("blood") != string::npos) score += 2;                   
    if (text.find("unconscious") != string::npos) score += 3;             
    if (text.find("trapped") != string::npos) score += 2;                 
    if (text.find("stuck") != string::npos) score += 2;                   
    
    
    if (score > 10) score = 10;
    return score;
}


int SeverityCalculator::getSeverityInputWithRole(string& selectedRole) {
    int choice;
    cout << endl << "=== SELECT EMERGENCY TYPE ===" << endl;
    cout << "1. Building Collapse (Rescue)" << endl;
    cout << "2. Fire Outbreak (Fire)" << endl;
    cout << "3. Medical Emergency (Medical)" << endl;
    cout << "4. Injury/Accident (Medical)" << endl;
    cout << "5. Blast (Fire)" << endl;
    cout << "6. Other" << endl;
    cout << "Enter Choice: ";
    cin >> choice;
    
    selectedRole = "";                          
    int severity = 1;                           
    
    
    if (choice == 1) {
        selectedRole = "Rescue";
        severity = 9;                           
    } 
    else if (choice == 2) {
        selectedRole = "Fire";
        severity = 9;                           
    } 
    else if (choice == 3) {
        selectedRole = "Medical";
        severity = 7;                           
    } 
    else if (choice == 4) {
        selectedRole = "Medical";
        severity = 8;                           
    } 
    else if (choice == 5) {
        selectedRole = "Fire";
        severity = 10;                          
    } 
    else if (choice == 6) {
        
        cout << "Describe the emergency: ";
        cin.ignore();                           
        string desc;
        getline(cin, desc);                     
        cout << "Select role for this emergency:" << endl;
        cout << "1. Fire" << endl;
        cout << "2. Medical" << endl;
        cout << "3. Rescue" << endl;
        cout << "Choice: ";
        int roleChoice;
        cin >> roleChoice;
        
        
        if (roleChoice == 1) {
            selectedRole = "Fire";
            severity = 8;
        } else if (roleChoice == 2) {
            selectedRole = "Medical";
            severity = 7;
        } else if (roleChoice == 3) {
            selectedRole = "Rescue";
            severity = 8;
        } else {
            selectedRole = "Medical";
            severity = 5;                       
        }
    } 
    else {
        
        selectedRole = "Medical";
        severity = 5;
    }
    
    return severity;
}

