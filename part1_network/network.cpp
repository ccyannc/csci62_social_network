#include "network.h"
#include <iostream>
#include <fstream>
#include <sstream>
using std::fstream;
using std::ws;

Network::Network() {}

User* Network::getUser(int id) {
    for (User* user:users_) {
        if (user->getId()==id) {
            return user;
        }
    } 
    return nullptr;
}

User* Network::getUserByName(string s) {

    for (User* user:users_) {
        if (s.compare(user->getName()) == 0) {
            return user;
        }
    }
    return nullptr;
}

void Network::addUser(User* u) {
    if (u == NULL) return;

    users_.push_back(u);
}

int Network::addConnection(string s1, string s2) {
    User* u1 = getUserByName(s1);
    User* u2 = getUserByName(s2);
    
    if (u1 == nullptr || u2 == nullptr) return -1;

    u1->addFriend(u2->getId());
    u2->addFriend(u1->getId());

    return 0;
}

int Network::deleteConnection(string s1, string s2) {

    User* u1 = getUserByName(s1);
    User* u2 = getUserByName(s2);
    
    if (u1 == nullptr || u2 == nullptr) return -1;

    u1->deleteFriend(u2->getId());
    u2->deleteFriend(u1->getId());

    return 0;
}

int Network::getId(string name) {

    for (User* user:users_) {
        if (name.compare(user->getName()) == 0) {
            return user->getId();
        }
    }

    return -1;
}

int Network::numUsers() {
    return users_.size();
}



void Network::readUsers(const char* fname) {
    string line;
    string name;
    std::ifstream file(fname);
    int id;
    int yob;
    int zip;
    int connection;

    if (!file.is_open()) return;

    // line 1
    getline(file, line);
    int num_users = std::stoi(line);

    for (int i = 0; i < num_users; i++) {
        set<int> int_set;

        getline(file, line);
        id = std::stoi(line);
        getline(file >> ws, line);
        name = line;
        getline(file >> ws, line);
        yob = std::stoi(line);
        getline(file >> ws, line);
        zip = std::stoi(line);
        getline(file >> ws, line);
        std::stringstream s(line);

        while (s >> connection) {
            int_set.insert(connection);
        }


        User* newUser = new User(id, name, yob, zip, int_set);
        addUser(newUser);
    }
}


void Network::writeUsers(const char* fname) {
    std::ofstream file(fname);
    file << users_.size() << std::endl;
    for (User* user:this->users_) {
        file << user->getId() << std::endl;
        file << "\t" << user->getName() << std::endl;
        file << "\t" << user->getYear() << std::endl;
        file << "\t" << user->getZip() << std::endl;
        file << "\t";
        for (int conn: user->getFriends()) {
            file << conn;
            file << " ";
        }
        file << std::endl;
    }
}
