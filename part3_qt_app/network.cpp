#include "post.h"
#include "network.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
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
    posts_.push_back(vector<Post*>());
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

    if (!file.is_open()) {
        std::cout << "Error: Could not open file " << fname << std::endl;
        return;
    }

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
	string bio = line;
        getline(file >> ws, line);
        std::stringstream s(line);

        while (s >> connection) {
            int_set.insert(connection);
        }


        User* newUser = new User(id, name, yob, zip, int_set, bio);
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
	file << "\t" << user->getBio() << std::endl;
        file << "\t";
        for (int conn: user->getFriends()) {
            file << conn;
            file << " ";
        }
        file << std::endl;
    }
}


void Network::bfs(int start, vector<int>& dist, vector<int>& parent) {
    
    std::queue<int> q;

    dist[start] = 0;
    parent[start] = -1;

    q.push(start);

    while (!q.empty()) {
        
        int u = q.front();
        q.pop();

        User* curr = getUser(u);
        set<int>& friends = curr->getFriends(); 
        
        for (auto f : friends) {
            if (dist[f] == -1) {
                dist[f] = dist[u] + 1;
                parent[f] = u;
                q.push(f);
            }
        }
    }
}

vector<int> Network::shortestPath(int from, int to) {
    
    int n = numUsers();
    vector<int> dist(n, -1);
    vector<int> parent(n, -1);

    bfs(from, dist, parent);

    if (dist[to] == -1) {
        return vector<int>();
    }

    vector<int> path;
    int curr = to;

    while (curr != -1) {
        path.push_back(curr);
        curr = parent[curr];

    }

    reverse(path.begin(), path.end());

    return path;
}

vector<int> Network::distanceUser(int from, int& to, int distance) {
    int n = numUsers();
    vector<int> dist(n, -1);
    vector<int> parent(n, -1);

    bfs(from, dist, parent);

    int target = -1;

    for (int i = 0; i < n; ++i) {
        if (dist[i] == distance) {
            target = i;
            break;
        }
    }

    if (target == -1) {
        to = -1;
        return vector<int>();
    }

    to = target;

    vector<int> path;
    int curr = target;

    while (curr != -1) {
        path.push_back(curr);
        curr = parent[curr];
    }

    reverse(path.begin(), path.end());

    return path;
}    


vector<int> Network::suggestFriends(int who, int& score) {
    
    vector<int> user_scores(numUsers(), 0);
    User* me = getUser(who);
    set<int>& my_friends = me->getFriends();

    for (int f1 : my_friends) {
        
        User* uf = getUser(f1);
        set<int>& f1_friends = uf->getFriends();
        
        for (int f2 : f1_friends) {

            if (f2 == who) continue;

            if (me->isFriend(f2)) continue;

            user_scores[f2]++;
        }

    }
    score = 0;

    for (auto u_score : user_scores) {
        if (u_score > score) score = u_score;
    }

    vector<int> result;
    if (score > 0) {
        for (int i = 0; i < user_scores.size(); ++i) {
            if (user_scores[i] == score) {
                result.push_back(i);
            }
        }
    }

    return result;
}

vector<vector<int>> Network::groups() {
    vector<vector<int>> result;
    int n = numUsers();
    vector<bool> visited(n, false);

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            vector<int> current_group;
            std::queue<int> q;
            
            q.push(i);
            visited[i] = true;

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                current_group.push_back(u);

                User* curr = getUser(u);
                set<int>& friends = curr->getFriends();

                for (int neighbor : friends) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            }
            result.push_back(current_group);
        }
    }

    return result;
}


void Network::addPost(Post* post) {
    if (post == nullptr) return;

    int profileId = post->getProfileId();

    if (profileId >= 0 && profileId < (int)posts_.size()) {

        if (post->getMessageId() == -1) {
            int maxId = -1;
            for (const auto& userPosts : posts_) {
                for (Post* p : userPosts) {
                    if (p->getMessageId() > maxId) {
                        maxId = p->getMessageId();
                    }
                }
            }
            post->setMessageId(maxId + 1);
        }

        posts_[profileId].push_back(post);
    }
}

vector<Post*> Network::getPosts(int id) {
    if (id >= 0 && id < (int)posts_.size()) {
        return posts_[id];
    }
    return vector<Post*>();
}

string Network::postDisplayString(Post* post) {
    string authorName = "Unknown";
    User* author = getUser(post->getAuthorId());
    if (author != nullptr) {
        authorName = author->getName();
    }
    return authorName + " wrote: " + post->toString();
}

string Network::getPostsString(int profileId, int howMany) {
    if (profileId < 0 || profileId >= (int)posts_.size()) {
        return "";
    }

    vector<Post*>& userPosts = posts_[profileId];
    string result = "";

    int count = 0;
    for (int i = userPosts.size() - 1; i >= 0 && count < howMany; --i) {
        result += postDisplayString(userPosts[i]);
        result += "\n\n";
        count++;
    }

    return result;
}

int Network::readPosts(const char* fname) {
    std::ifstream file(fname);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file " << fname << std::endl;
        return -1;
    }

    string line;
    getline(file, line);
    int numPosts;
    try {
        numPosts = std::stoi(line);
    } catch (...) {
        return -1;
    }

    for (int i = 0; i < numPosts; ++i) {
        int msgId, profileId, authorId;
        string message, url, temp;

        getline(file, line);
        if (line.empty()) { i--; continue; }
        msgId = std::stoi(line);

        getline(file, message);
        if (!message.empty() && message[0] == '\t') message = message.substr(1);

        getline(file, temp);
        profileId = std::stoi(temp);

        getline(file, temp);
        authorId = std::stoi(temp);

        getline(file, temp);
        std::set<int> likedUsers;
        if (!temp.empty() && temp[0] == '\t') temp = temp.substr(1);
        std::stringstream ss(temp);
        int likerId;
        while (ss >> likerId) {
            likedUsers.insert(likerId);
        }

        getline(file, url);
        bool isLinkPost = false;

        if (!url.empty()) {
            if (url[0] == '\t') {
                url = url.substr(1);
            }
            if (!url.empty()) {
                isLinkPost = true;
            }
        }

        Post* p;
        if (isLinkPost) {
            p = new LinkPost(profileId, authorId, message, likedUsers, url);
        } else {
            p = new Post(profileId, authorId, message, likedUsers);
        }

        p->setMessageId(msgId);

        if (profileId >= 0 && profileId < (int)posts_.size()) {
            posts_[profileId].push_back(p);
        }
    }

    return 0;
}

bool comparePosts(Post* a, Post* b) {
    return a->getMessageId() < b->getMessageId();
}

int Network::writePosts(const char* fname) {
    std::ofstream file(fname);
    if (!file.is_open()) return -1;

    vector<Post*> allPosts;
    for (const auto& userPosts : posts_) {
        for (Post* p : userPosts) {
            allPosts.push_back(p);
        }
    }

    std::sort(allPosts.begin(), allPosts.end(), comparePosts);

    file << allPosts.size() << std::endl;

    for (Post* p : allPosts) {
        file << p->getMessageId() << std::endl;
        file << "\t" << p->getMessage() << std::endl;
        file << "\t" << p->getProfileId() << std::endl;
        file << "\t" << p->getAuthorId() << std::endl;
        
        file << "\t";
        for (int likerId : p->getLikedUsers()) {
            file << likerId << " ";
        }
        file << std::endl;

        if (p->getURL().empty()) {
            file << "\t" << std::endl;
        } else {
            file << "\t" << p->getURL() << std::endl;
        }
    }

    return 0;
}
