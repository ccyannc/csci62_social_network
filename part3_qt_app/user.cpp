#include "user.h"

User::User() {
    id_ = 1;
    name_ = "John Smith";
    year_ = 1990;
    zip_ = 92130;
    friends_ =  {2, 3, 4};
    bio_ = "Hi, I am a new User!";
}

User::User(int id, string name, int year, int zip, set<int> friends, string bio) {
    id_ = id;
    name_ = name;
    year_ = year;
    zip_ = zip;
    friends_ = friends;
    bio_ = bio;
}

string User::getBio() { return bio_; }
void User::setBio(string newBio) { bio_ = newBio; }

int User::getId() {
    return id_;
}

string User::getName() {
    return name_;
}

int User::getYear() {
    return year_;
}

int User::getZip() {
    return zip_;
}

set<int>& User::getFriends() {
    set<int> &temp = this->friends_;
    return temp;
}

void User::addFriend(int id) {
    if (!isFriend(id)) {
        friends_.insert(id);
    }
}

void User::deleteFriend(int id) {
    if (isFriend(id)) {
        friends_.erase(id);
    }
}

bool User::isFriend(int id) {
    return friends_.count(id);
}


        

