#ifndef POST_H
#define POST_H

#include <string>

class Post {
public:
    Post();
    Post(int profileId, int authorId, std::string message, int likes);
    int getMessageId();
    void setMessageId(int id);
    int getProfileId();
    int getAuthorId();
    std::string getMessage();
    int getLikes();
    virtual std::string getURL();
    virtual std::string toString();

private:
    int messageId_;
    int profileId_;
    int authorId_;
    std::string message_;
    int likes_;
};

class LinkPost : public Post {
public:
    LinkPost();
    LinkPost(int profileId, int authorId, std::string message, int likes, std::string url);
    virtual std::string getURL();
    virtual std::string toString();

private:
    std::string url_;
};

#endif
