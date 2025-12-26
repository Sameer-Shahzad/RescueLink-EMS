#ifndef PUBLIC_H
#define PUBLIC_H

#include "SOS.struct.h"
#include <iostream>

using namespace std;

class HeadOffice;


class PublicPortal {
private:
    HeadOffice* hq;                           
    
public:

    PublicPortal();
    void reportEmergency();
    void viewZones();
    void showMenu();
};

#endif
