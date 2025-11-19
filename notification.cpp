#include "notification.h"
#include "function.h"
#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;
string getCurrentDate() {
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    char buf[20];
    strftime(buf, 20, "%Y-%m-%d", &ltm);
    return string(buf);
}
void viewNotifications() {
    cout << "------------------------------------------------------Notifications------------------------------------------------------\n";
    if (allNotifications.empty()) {
        cout << "No notifications found.\n";
        return;
    }
    for (auto it = allNotifications.rbegin(); it != allNotifications.rend(); ++it) {
        cout << "== " << it->title << " ==\n";
        cout << "ID: " << it->notificationID << " | Author: " << it->authorUsername << " | Date: " << it->date << "\n";
        cout << "Content: " << it->content << "\n";
        cout << "----------------------------------------------------------------------\n";
    }
}
void createNotification(User& admin) {
    Notification newNoti;
    newNoti.notificationID = allNotifications.empty() ? 1 : allNotifications.back().notificationID + 1;
    newNoti.authorUsername = admin.username;
    newNoti.date = getCurrentDate();

    cout << "Enter Notification Title: ";
    cin.ignore();
    getline(cin, newNoti.title);
    cout << "Enter Notification Content: ";
    getline(cin, newNoti.content);

    allNotifications.push_back(newNoti);
    cout << "Notification (ID: " << newNoti.notificationID << ") created successfully.\n";
}
void deleteNotification() {
    cout << "Enter Notification ID to delete: ";
    int id;
    cin >> id;
    auto it = std::remove_if(allNotifications.begin(), allNotifications.end(),
        [id](const Notification& n) {
            return n.notificationID == id;
        });

    if (it != allNotifications.end()) {
        allNotifications.erase(it, allNotifications.end());
        cout << "Notification " << id << " deleted successfully.\n";
    }
    else {
        cout << "Notification ID " << id << " not found.\n";
    }
}
void manageNotifications(User& admin) {
    cout << "------------------------------------------------------Manage Notifications------------------------------------------------------\n";
    cout << "1. View All Notifications\n";
    cout << "2. Create New Notification\n";
    cout << "3. Delete Notification\n";
    cout << "Select an option: ";
    int choice;
    cin >> choice;
    switch (choice) {
    case 1:
        viewNotifications();
        break;
    case 2:
        createNotification(admin);
        break;
    case 3:
        deleteNotification();
        break;
    default:
        cout << "Invalid option.\n";
        break;
    }
}