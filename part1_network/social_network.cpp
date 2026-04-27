#include <iostream>
#include <string>
#include <vector>
#include "network.h"
#include "user.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        return 1;
    }

    Network network;
    network.readUsers(argv[1]);

    int choice;
    while (true) {
        cout << "1: Add a user" << endl;
        cout << "2: Add friend connection" << endl;
        cout << "3: Delete friend connection" << endl;
        cout << "4: Write to file" << endl;
        cout << "5: Exit" << endl;
        cout << "> ";
        
        cin >> choice;

        if (choice == 1) {
            string fn, ln;
            int year, zip;
            cin >> fn >> ln >> year >> zip;
            string name = fn + " " + ln;
            User* newUser = new User(network.numUsers(), name, year, zip, set<int>());
            network.addUser(newUser);
        } 
        else if (choice == 2) {
            string f1, l1, f2, l2;
            cin >> f1 >> l1 >> f2 >> l2;
            if (network.addConnection(f1 + " " + l1, f2 + " " + l2) == -1) {
                cout << "User does not exist." << endl;
            }
        } 
        else if (choice == 3) {
            string f1, l1, f2, l2;
            cin >> f1 >> l1 >> f2 >> l2;
            if (network.deleteConnection(f1 + " " + l1, f2 + " " + l2) == -1) {
                cout << "users are not friends or incorrect names" << endl;
            }
        } 
        else if (choice == 4) {
            string outFileName;
            cin >> outFileName;
            network.writeUsers(outFileName.c_str());
            cout << network.numUsers() << " users written to file." << endl;
        } 
        else {
            break;
        }
    }

    return 0;
}
