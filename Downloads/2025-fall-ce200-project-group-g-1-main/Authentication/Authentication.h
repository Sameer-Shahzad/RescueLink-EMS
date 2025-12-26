#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include "User.h"
#include <string>

using namespace std;

class Authentication {
private:
    User** users;                
    int userCount;              
    int maxUsers;               

public:
    
    Authentication(int maxUserCapacity = 50);
    ~Authentication();

    
    bool loadUsersFromFile(string filename);

    
    User* authenticateUser(string username, string password);

    
    User* getUser(string username);

    
    int getUserCount() const;

    
    int getMaxUsers() const;

    
    User* getUserAtIndex(int index);
};

#endif
