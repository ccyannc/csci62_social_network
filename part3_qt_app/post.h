#ifndef POST_H
#define POST_H

#include <string>
#include <set>

class Post {
public:
    //pre: none
    //post: post object
    Post();
    //pre: post object parameters
    //post: post object
    Post(int profileId, int authorId, std::string message, std::set<int> likedUsers);
    //pre: none
    //post: gets message id
    int getMessageId();
    //pre: message id
    //post: none
    void setMessageId(int id);
    //pre: none
    //post: profile id
    int getProfileId();
    //pre: none
    //post: author id
    int getAuthorId();
    //pre: none
    //post: message as string
    std::string getMessage();
    //pre: none
    //post: likes as int
    int getLikes();
    //pre: none
    //post: url string for linkpost
    virtual std::string getURL();
    //pre: none
    //post: tostring for linkpost
    virtual std::string toString();
    void addLike(int userId);
    void removeLike(int userId);
    bool hasLiked(int userId);
    std::set<int>& getLikedUsers();
private:
    int messageId_;
    int profileId_;
    int authorId_;
    std::string message_;
    std::set<int> likedUsers_;
};

class LinkPost : public Post {
public:
    //pre: none
    //post: linkpost object
    LinkPost();
    //pre: linkpost params
    //post: linkpost object
    LinkPost(int profileId, int authorId, std::string message, std::set<int> likedUsers, std::string url);
    //pre: none
    //post: url string for linkpost
    virtual std::string getURL();
    //pre: none
    //post: tostring for linkpost
    virtual std::string toString();

private:
    std::string url_;
};

#endif
