#ifndef SOCIALNETWORKWINDOW_H
#define SOCIALNETWORKWINDOW_H

#include <QMainWindow>
#include <QString>
#include "network.h"
#include "user.h"

QT_BEGIN_NAMESPACE
namespace Ui { class SocialNetworkWindow; }
QT_END_NAMESPACE

class SocialNetworkWindow : public QMainWindow
{
    Q_OBJECT

public:
    SocialNetworkWindow(QWidget *parent = nullptr);
    ~SocialNetworkWindow();

private slots:
    //pre: none
    //post: none
    void onLoginClicked();
    //pre: row and column clicked
    //post: none
    void onFriendClicked(int row, int column);
    //pre: row and column clicked
    //post: none
    void onSuggestedFriendClicked(int row, int column);
    //pre: none
    //post: none
    void onAddFriendClicked();
    //pre: none
    //post: none
    void onBackToProfileClicked();
    //pre: none
    //post: none
    void onAddPostClicked();
    //pre: none
    //post: none
    void onSaveBioClicked();
    //pre: none
    //post: none
    void onLikePostClicked();

private:
    Ui::SocialNetworkWindow *ui;

    Network *net;
    User *loggedInUser;
    User *displayedUser;

    //pre: none
    //post: none
    void display();
    //pre: none
    //post: none
    void displayFriends();
    //pre: none
    //post: none
    void displaySuggestions();
    //pre: none
    //post: none
    void displayPosts();
};

#endif

