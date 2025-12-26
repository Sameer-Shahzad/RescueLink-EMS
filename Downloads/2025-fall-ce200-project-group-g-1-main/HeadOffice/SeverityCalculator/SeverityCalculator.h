#ifndef SEVERITY_CALCULATOR_H
#define SEVERITY_CALCULATOR_H

#include <string>
#include <iostream>

using namespace std;



class SeverityCalculator {
public:
    
    static int getSeverityInputWithRole(string& selectedRole);
    
    
    static string toLowerCase(string str);
    
    
    static int analyzeDescription(string desc);
};

#endif
