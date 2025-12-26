#ifndef RESOURCE_STRUCT_H
#define RESOURCE_STRUCT_H

#include <string>

using namespace std;



struct Resource {
    string name;                
    int quantity;               
    string type;                
        
    Resource() {
        name = "";
        quantity = 0;
        type = "Supply";
    }
    
    
    Resource(string n, int qty, string t) {
        name = n;
        quantity = qty;
        type = t;
    }
    
   
};

#endif
