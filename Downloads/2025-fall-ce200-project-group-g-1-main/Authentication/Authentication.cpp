#include "Authentication.h"
#include "../nlohmann/json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;
using namespace std;

Authentication::Authentication(int maxUserCapacity) {
    maxUsers = maxUserCapacity;
    users = new User*[maxUsers];
    userCount = 0;
    
    
    for (int i = 0; i < maxUsers; i++) {
        users[i] = nullptr;
    }
}

Authentication::~Authentication() {
    
    for (int i = 0; i < userCount; i++) {
        delete users[i];
    }
    
    delete[] users;
}

bool Authentication::loadUsersFromFile(string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        return false;           
    }

    json j;
    file >> j;                  
    file.close();

    if (!j.contains("users")) {
        return false;           
    }

    userCount = 0;
    
    for (auto& userJson : j["users"]) {
        if (userCount >= maxUsers) break;   

        
        User* newUser = new User();
        newUser->setUsername(userJson["username"]);
        newUser->setPassword(userJson["password"]);
        newUser->setRole(userJson["role"]);
        newUser->setLinkedID(userJson["linkedID"]);
        
        users[userCount] = newUser;
        userCount++;
    }

    return true;                
}

User* Authentication::authenticateUser(string username, string password) {
    
    for (int i = 0; i < userCount; i++) {
        if (users[i] && users[i]->getUsername() == username && 
            users[i]->getPassword() == password) {
            return users[i];    
        }
    }
    return nullptr;             
}

User* Authentication::getUser(string username) {
    
    for (int i = 0; i < userCount; i++) {
        if (users[i] && users[i]->getUsername() == username) {
            return users[i];    
        }
    }
    return nullptr;             
}

int Authentication::getUserCount() const {
    return userCount;
}

int Authentication::getMaxUsers() const {
    return maxUsers;
}

User* Authentication::getUserAtIndex(int index) {
    if (index >= 0 && index < userCount && users[index]) {
        return users[index];    
    }
    return nullptr;             
}
