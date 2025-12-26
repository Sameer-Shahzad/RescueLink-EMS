#include "User.h"

using namespace std;


User::User() {
    username = "";
    password = "";
    role = "";
    linkedID = -1;
}


User::User(string uname, string pwd, string r, int id) {
    username = uname;
    password = pwd;
    role = r;
    linkedID = id;
}


string User::getUsername() const {
    return username;
}


void User::setUsername(string uname) {
    username = uname;
}


string User::getPassword() const {
    return password;
}


void User::setPassword(string pwd) {
    password = pwd;
}


string User::getRole() const {
    return role;
}


void User::setRole(string r) {
    role = r;
}


int User::getLinkedID() const {
    return linkedID;
}


void User::setLinkedID(int id) {
    linkedID = id;
}
