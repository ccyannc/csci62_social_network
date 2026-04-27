#include "post.h"
#include <string>

Post::Post() {
    messageId_ = -1;
    profileId_ = 0;
    authorId_ = 0;
    message_ = "";
    likedUsers_ = std::set<int>();
}

Post::Post(int profileId, int authorId, std::string message, std::set<int> likedUsers) {
    messageId_ = -1;
    profileId_ = profileId;
    authorId_ = authorId;
    message_ = message;
    likedUsers_ = likedUsers;
}

int Post::getMessageId() {
    return messageId_;
}

void Post::setMessageId(int id) {
    messageId_ = id;
}

int Post::getProfileId() {
    return profileId_;
}

int Post::getAuthorId() {
    return authorId_;
}

std::string Post::getMessage() {
    return message_;
}

int Post::getLikes() { return likedUsers_.size(); }
void Post::addLike(int userId) { likedUsers_.insert(userId); }
void Post::removeLike(int userId) { likedUsers_.erase(userId); }
bool Post::hasLiked(int userId) { return likedUsers_.count(userId) > 0; }
std::set<int>& Post::getLikedUsers() { return likedUsers_; }

std::string Post::getURL() {
    return "";
}

std::string Post::toString() {
    return message_ + " (" + std::to_string(getLikes()) + " likes)";
}

LinkPost::LinkPost() : Post() {
    url_ = "";
}

LinkPost::LinkPost(int profileId, int authorId, std::string message, std::set<int> likedUsers, std::string url)
    : Post(profileId, authorId, message, likedUsers) {
    url_ = url;
}

std::string LinkPost::getURL() {
    return url_;
}

std::string LinkPost::toString() {
    return getMessage() + " (url: " + url_ + ") (" + std::to_string(getLikes()) + " likes)";
}
