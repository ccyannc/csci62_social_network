#ifndef USER_H
#define USER_H

#include <set>
#include <string>

using std::string;
using std::set;

class User {

public:
    // pre: none
    // post: creates an empty User 
    User();
    // pre: none
    // post: creates a User with specified args
    User(int id, string name, int year, int zip, set<int> friends, string bio);
    // pre: none
    // post: returns object private variable ID as int
    int getId();
    // pre: none
    // post: returns object private variable name
    string getName();
    // pre: none
    // post: returns object private variable year
    int getYear();
    // pre: none
    // post: returns object private variable Zip Code
    int getZip();
    // pre: none
    // post: returns object private variable friends, type set<int>
    set<int> &getFriends();

    // pre: int id
    // post: none
    void addFriend(int id);
    // pre: int id  
    // post: none
    void deleteFriend(int id);
    // pre: int id
    // post: returns boolean indicating if object user is friend with inserted ID object
    bool isFriend(int id);
    // pre: none
    // post: returns the user's bio
    string getBio();
    // pre: valid string indicating new bio
    // post: none, updates the user's bio
    void setBio(string newBio);

private:
    int id_;
    string name_;
    int year_;
    int zip_;
    set<int> friends_;
    string bio_;
        
};

#endif



    
