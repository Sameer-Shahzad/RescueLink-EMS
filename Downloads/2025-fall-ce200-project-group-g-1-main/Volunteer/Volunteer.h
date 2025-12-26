#ifndef VOLUNTEER_H
#define VOLUNTEER_H

#include "Volunteer.struct.h"
#include "../Public/SOS.struct.h"
#include <iostream>

using namespace std;


class HeadOffice;
class Station;

class VolunteerPortal {
private:
    Volunteer* volunteer;
    Station* station;
    HeadOffice* hq;
    
public:

    VolunteerPortal(Volunteer* vol, Station* st);
    
    void viewProfile();
    void viewAssignedMission();
    void selectResourceAndStart();
    void viewNavigationRoute();
    void completeMission();
    void takeFatigueBreak();
    void viewZones();
    void viewAnalytics();
    
    void showMenu();
};

#endif
