#ifndef USER_H
#define USER_H

#include <string>

using namespace std;



class User {
private:
    string username;            
    string password;            
    string role;                
    int linkedID;               

public:
    
    User();
    User(string uname, string pwd, string r, int id);

    
    string getUsername() const;
    string getPassword() const;
    string getRole() const;
    int getLinkedID() const;

    
    void setUsername(string uname);
    void setPassword(string pwd);
    void setRole(string r);
    void setLinkedID(int id);
};

#endif
