#ifndef NETWORK_H
#define NETWORK_H


#include "user.h"
#include <vector>
#include <string>
using std::vector;
using std::string;

class Network {

public:
    //pre: none
    //post: empty network object
    Network();
    //pre: user id
    //post: user pointer with associated id
    User* getUser(int id);
    //pre: string s (name of user object)
    //post: user pointer with associated name
    User* getUserByName(string s);
    //pre: user object pointer
    //post: adds user to network
    void addUser(User*);
    //pre: two strings indicating two different names
    //post: adds connection between two users with associated names s1 and s2
    int addConnection(string s1, string s2);
    //pre: two strings s1 and s2 denoting user names
    //post: deletes friend connection between two users
    int deleteConnection(string s1, string s2);
    //pre: string name
    //post: objectid with associated string
    int getId(string name);
    //pre: none
    //post: number of users in network returned as int
    int numUsers();
    
    //pre: file pointer with users
    //post: reads users from file into network
    void readUsers(const char*);
    //pre: file pointer
    //post: writes users from network into file
    void writeUsers(const char*);
    
private:
    vector<User*> users_;
    

};

#endif


