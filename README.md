# Simple C++ Social Network


SCU's CSCI 62 Term Project:
A lightweight, desktop-based social network application built with C++ and the Qt framework. This project simulates a basic social media platform, utilizing graph data structures and algorithms to manage user connections and interactions.

## 📂 Project Structure

This repository is broken down into three iterative parts, showing the progression of the application from a basic console engine to a full GUI application:

* **`part1_network`**: The base application containing the core graph data structures, user profiles, and connection logic.
* **`part2_posts`**: Builds on top of part 1 by adding the ability for users to create, view, and interact with posts.
* **`part3_qt_app`**: The complete final application, building upon part 2 by integrating the Qt-based Graphical User Interface (GUI).

## 🚀 Features

* **User Profiles:** Log in with your username to view your personal dashboard, update your bio, and see your friends list.
* **Friend Suggestions:** Get automated friend recommendations based on mutual connections (powered by Breadth-First Search algorithms).
* **Networking:** Navigate to other users' profiles to add them as friends.
* **Newsfeed & Posts:** Write new posts and view a chronological feed of recent posts from users.
* **Interactions:** "Like" and "Unlike" posts directly from the feed. 
* **Persistent Storage:** User data, connections, posts, and likes are saved to and loaded from local text files (`users.txt` and `posts.txt`).

## 🛠️ Technologies Used

* **Language:** C++17
* **Framework:** Qt (Core, GUI, Widgets)
* **Core Concepts:** Graph theory, Breadth-First Search (BFS), Object-Oriented Programming (OOP)

## Build Instructions

1. Ensure you have **Qt Creator** and the Qt framework installed on your machine.
2. Clone this repository.
3. Navigate to the **`part3_qt_app`** folder and open the project file (e.g., `hw.pro`) in Qt Creator.
4. Make sure you have valid `users.txt` and `posts.txt` files in your build directory (or update the file paths in the code).
5. Build and run the project.