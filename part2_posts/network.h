#ifndef NETWORK_H
#define NETWORK_H

#include "post.h"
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
    //pre: two users ids 
    //post: returns shortest relational distance between two users:
    vector<int> shortestPath(int from, int to);
    //pre: 
    //post:
    vector<int> distanceUser(int from, int& to, int distance);
    //pre: user, empty reference object score
    //post: returns highest scoring friend suggestions in score
    vector<int> suggestFriends(int who, int& score);
    //pre: none
    //post: returns connected components of network
    vector<vector<int>> groups();
    //pre: user int, distance vector, and parent vector
    //post: none
    void bfs(int user, vector<int>& dist, vector<int>& parent);
    //pre: post pointer
    //post: none
    void addPost(Post* post);
    //pre: id
    //post: vector of post pointers
    vector<Post*> getPosts(int id);
    //pre: profile id and how many posts, both int
    //post: posts string
    string getPostsString(int profileId, int howMany);
    //pre: post pointer
    //post: display string
    string postDisplayString(Post* post);
    //pre: file name
    //post: int indicating success
    int readPosts(const char* fname);
    //pre: file name
    //post: int indicating success
    int writePosts(const char* fname);
private:
    vector<User*> users_;
    vector<vector<Post*>> posts_;    

};

#endif


