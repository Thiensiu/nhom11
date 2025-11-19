#include "function.h"
#include <iostream>
#include <fstream>  
#include <sstream>  
#include <vector>
#include <algorithm> 
using namespace std;
vector<User> allUsers;
vector<Course> allCourses;
vector<Registration> allRegistrations;
vector<Notification> allNotifications;
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}
void loadUsersFromFile() {
    ifstream file("students.txt");
    if (!file.is_open()) {
        allUsers.push_back({ "admin", "adminpass", "admin", "Nguyen Ngoc Thien", "admin@school.edu", "2000-01-01", "Other", "N/A" });
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        User tempUser;
        string tempRole;
        getline(ss, tempUser.username, ',');
        getline(ss, tempUser.password, ',');
        getline(ss, tempRole, ',');
        tempUser.role = trim(tempRole);
        getline(ss, tempUser.fullname, ',');
        getline(ss, tempUser.email, ',');
        getline(ss, tempUser.dob, ',');
        getline(ss, tempUser.gender, ',');
        getline(ss, tempUser.studentID, ',');
        tempUser.studentID = trim(tempUser.studentID);
        if (tempUser.studentID.empty()) tempUser.studentID = "N/A";
        tempUser.username = trim(tempUser.username);
        tempUser.password = trim(tempUser.password);
        allUsers.push_back(tempUser);
    }
    file.close();
}
void saveUsersToFile() {
    ofstream file("students.txt");
    if (!file.is_open()) {
        return;
    }
    for (const auto& user : allUsers) {
        file << user.username << "," << user.password << "," << user.role << ","
            << user.fullname << "," << user.email << "," << user.dob << "," << user.gender << "," << user.studentID << "\n";
    }
    file.close();
}
void loadCoursesFromFile() {
    ifstream file("courses.txt");
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Course c;
        string prereqRaw;
        getline(ss, c.courseID, ',');
        getline(ss, c.courseName, ',');
        getline(ss, c.InstructorUsername, ',');
        getline(ss, c.schedule, ',');
        ss >> c.maxStudents; ss.ignore();
        ss >> c.currentStudents; ss.ignore();
        ss >> c.credits; ss.ignore();
        getline(ss, prereqRaw, ',');
        if (prereqRaw != "N/A" && !prereqRaw.empty()) {
            stringstream ssPre(prereqRaw);
            string p;
            while (getline(ssPre, p, ';')) {
                c.prerequisites.push_back(p);
            }
        }
        allCourses.push_back(c);
    }
    file.close();
}
void saveCoursesToFile() {
    ofstream file("courses.txt");
    if (!file.is_open()) return;
    for (const auto& c : allCourses) {
        file << c.courseID << "," << c.courseName << "," << c.InstructorUsername << ","
            << c.schedule << "," << c.maxStudents << "," << c.currentStudents << "," << c.credits << ",";
        if (c.prerequisites.empty()) {
            file << "N/A";
        }
        else {
            for (size_t i = 0; i < c.prerequisites.size(); ++i) {
                file << c.prerequisites[i] << (i == c.prerequisites.size() - 1 ? "" : ";");
            }
        }
        file << "\n";
    }
    file.close();
}
void loadRegistrationsFromFile() {
    ifstream file("registrations.txt");
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Registration r;
        getline(ss, r.studentUsername, ',');
        getline(ss, r.courseID, ',');
        ss >> r.score; ss.ignore();
        getline(ss, r.paymentStatus, ',');
        allRegistrations.push_back(r);
    }
    file.close();
}
void saveRegistrationsToFile() {
    ofstream file("registrations.txt");
    if (!file.is_open()) return;
    for (const auto& r : allRegistrations) {
        file << r.studentUsername << "," << r.courseID << "," << r.score << "," << r.paymentStatus << "\n";
    }
    file.close();
}
void loadData() {
    loadUsersFromFile();
    loadCoursesFromFile();
    loadRegistrationsFromFile();
    if (allUsers.empty()) {
        allUsers.push_back({ "admin", "adminpass", "admin", "Nguyen Ngoc Thien", "adminthien@school.edu", "2006-12-29", "Male", "N/A" });
        saveUsersToFile();
    }
}
void saveData() {
    saveUsersToFile();
    saveCoursesToFile();
    saveRegistrationsToFile();
}