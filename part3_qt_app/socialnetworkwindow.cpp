#include "socialnetworkwindow.h"
#include "ui_socialnetworkwindow.h"
#include <QString>
#include <QTableWidgetItem>
#include <set>
#include <vector>

SocialNetworkWindow::SocialNetworkWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SocialNetworkWindow)
{
    ui->setupUi(this);

    net = new Network();
    loggedInUser = nullptr;
    displayedUser = nullptr;

    net->readUsers("users.txt");
    net->readPosts("posts.txt");

    connect(ui->loginButton, &QPushButton::clicked, this, &SocialNetworkWindow::onLoginClicked);
    connect(ui->backToProfileButton, &QPushButton::clicked, this, &SocialNetworkWindow::onBackToProfileClicked);
    connect(ui->addDisplayedUserButton, &QPushButton::clicked, this, &SocialNetworkWindow::onAddFriendClicked);
    connect(ui->addPostButton, &QPushButton::clicked, this, &SocialNetworkWindow::onAddPostClicked);

    connect(ui->friendsTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::onFriendClicked);
    connect(ui->friendSuggestionsTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::onSuggestedFriendClicked);
    connect(ui->saveBioButton, &QPushButton::clicked, this, &SocialNetworkWindow::onSaveBioClicked);

    display();
}

SocialNetworkWindow::~SocialNetworkWindow()
{
    delete ui;
    delete net;
}

void SocialNetworkWindow::onLoginClicked() {
    std::string inputName = ui->loginTextEdit->toPlainText().toStdString();
    User* user = net->getUserByName(inputName);

    if (user != nullptr) {
        loggedInUser = user;
        displayedUser = user;
        display();
    } else {
        ui->loginPromptLabel->setText("User not found. Try again.");
        ui->loginTextEdit->clear();
    }
}

void SocialNetworkWindow::onFriendClicked(int row, int column) {
    QString friendName = ui->friendsTable->item(row, column)->text();
    User* user = net->getUserByName(friendName.toStdString());
    if (user != nullptr) {
        displayedUser = user;
        display();
    }
}

void SocialNetworkWindow::onSuggestedFriendClicked(int row, int column) {
    QString suggestedName = ui->friendSuggestionsTable->item(row, column)->text();
    User* user = net->getUserByName(suggestedName.toStdString());
    if (user != nullptr) {
        displayedUser = user;
        display();
    }
}

void SocialNetworkWindow::onAddFriendClicked() {
    if (loggedInUser != nullptr && displayedUser != nullptr) {
        net->addConnection(loggedInUser->getName(), displayedUser->getName());
        net->writeUsers("users.txt");
        display();
    }
}

void SocialNetworkWindow::onBackToProfileClicked() {
    displayedUser = loggedInUser;
    display();
}

void SocialNetworkWindow::onAddPostClicked() {
    std::string postText = ui->newPostTextEdit->toPlainText().toStdString();

    if (!postText.empty() && loggedInUser != nullptr && displayedUser != nullptr) {
        std::set<int> emptyLikes;
        Post* newPost = new Post(displayedUser->getId(), loggedInUser->getId(), postText, emptyLikes);
        net->addPost(newPost);
        net->writePosts("posts.txt");
        ui->newPostTextEdit->clear();
        display();
    }
}

void SocialNetworkWindow::display() {
    if (loggedInUser == nullptr) {
        ui->loginWidgetGroup->show();
        ui->profileWidgetGroup->hide();
        return;
    }

    ui->loginWidgetGroup->hide();
    ui->profileWidgetGroup->show();

    ui->bioTextEdit->setText(QString::fromStdString(displayedUser->getBio()));

    if (loggedInUser == displayedUser) {
        ui->profileHeaderLabel->setText("My Profile");
        ui->friendSuggestionsTable->show();
        ui->backToProfileButton->hide();
        ui->addDisplayedUserButton->hide();

        ui->bioTextEdit->setReadOnly(false);
        ui->saveBioButton->show();
        displaySuggestions();
    } else {
        QString headerText = QString::fromStdString(displayedUser->getName()) + "'s Profile";
        ui->profileHeaderLabel->setText(headerText);
        ui->friendSuggestionsTable->hide();
        ui->backToProfileButton->show();
        ui->addDisplayedUserButton->show();

        ui->bioTextEdit->setReadOnly(true);
        ui->saveBioButton->hide();
    }

    displayFriends();
    displayPosts();

    if (loggedInUser == displayedUser) {
        ui->profileHeaderLabel->setText("My Profile");
        ui->friendSuggestionsTable->show();
        ui->backToProfileButton->hide();
        ui->addDisplayedUserButton->hide();
        displaySuggestions();
    } else {
        QString headerText = QString::fromStdString(displayedUser->getName()) + "'s Profile";
        ui->profileHeaderLabel->setText(headerText);
        ui->friendSuggestionsTable->hide();
        ui->backToProfileButton->show();
        ui->addDisplayedUserButton->show();
    }
}

void SocialNetworkWindow::displayFriends() {
    std::set<int>& friends = displayedUser->getFriends();

    ui->friendsTable->clearContents();
    ui->friendsTable->setRowCount(friends.size());
    ui->friendsTable->setColumnCount(1);

    int row = 0;
    for (int friendId : friends) {
        User* friendUser = net->getUser(friendId);
        if (friendUser != nullptr) {
            QString friendName = QString::fromStdString(friendUser->getName());
            QTableWidgetItem *item = new QTableWidgetItem(friendName);
            ui->friendsTable->setItem(row, 0, item);
            row++;
        }
    }
}

void SocialNetworkWindow::displaySuggestions() {
    int score = 0;
    std::vector<int> suggestions = net->suggestFriends(loggedInUser->getId(), score);

    ui->friendSuggestionsTable->clearContents();
    ui->friendSuggestionsTable->setRowCount(suggestions.size());
    ui->friendSuggestionsTable->setColumnCount(1);

    for (size_t i = 0; i < suggestions.size(); ++i) {
        User* suggestedUser = net->getUser(suggestions[i]);
        if (suggestedUser != nullptr) {
            QString suggestedName = QString::fromStdString(suggestedUser->getName());
            QTableWidgetItem *item = new QTableWidgetItem(suggestedName);
            ui->friendSuggestionsTable->setItem(i, 0, item);
        }
    }
}

void SocialNetworkWindow::displayPosts() {
    std::vector<Post*> userPosts = net->getPosts(displayedUser->getId());

    ui->postsTable->clearContents();
    ui->postsTable->setRowCount(userPosts.size());
    ui->postsTable->setColumnCount(2);

    int row = 0;
    for (int i = userPosts.size() - 1; i >= 0; --i) {
        Post* p = userPosts[i];

        QString postText = QString::fromStdString(net->postDisplayString(p));
        QTableWidgetItem* textItem = new QTableWidgetItem(postText);
        ui->postsTable->setItem(row, 0, textItem);

        QPushButton* likeBtn = new QPushButton();
        if (p->hasLiked(loggedInUser->getId())) {
            likeBtn->setText("Unlike (" + QString::number(p->getLikes()) + ")");
        } else {
            likeBtn->setText("Like (" + QString::number(p->getLikes()) + ")");
        }
        likeBtn->setProperty("postIndex", i);
        connect(likeBtn, &QPushButton::clicked, this, &SocialNetworkWindow::onLikePostClicked);

        ui->postsTable->setCellWidget(row, 1, likeBtn);
        row++;
    }

    ui->postsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->postsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
}


void SocialNetworkWindow::onSaveBioClicked() {
    if (loggedInUser != nullptr) {
        std::string newBio = ui->bioTextEdit->toPlainText().toStdString();
        loggedInUser->setBio(newBio);
        net->writeUsers("users.txt");
        display();
    }
}

void SocialNetworkWindow::onLikePostClicked() {
    QPushButton* clickedButton = qobject_cast<QPushButton*>(sender());
    if (clickedButton) {
        int index = clickedButton->property("postIndex").toInt();

        std::vector<Post*> userPosts = net->getPosts(displayedUser->getId());
        if (index >= 0 && index < userPosts.size()) {
            Post* p = userPosts[index];

            if (p->hasLiked(loggedInUser->getId())) {
                p->removeLike(loggedInUser->getId());
            } else {
                p->addLike(loggedInUser->getId());
            }

            net->writePosts("posts.txt");
            display();
        }
    }
}
