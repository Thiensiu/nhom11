#pragma once
#include <string>
#include <vector>
using namespace std;
struct User {
    string username;
    string password;
    string role;
    string fullname;
    string email;
    string dob;
    string gender;
	string studentID;
};
struct Course {
    string courseID;
    string courseName;
    string InstructorUsername;
    string schedule;
    int maxStudents;
    int currentStudents;
    int credits;
    vector<string> prerequisites;
};
struct Registration {
    string studentUsername;
    string courseID;
    double score;
    string paymentStatus;
};
struct Notification {
    int notificationID;
    string title;
    string content;
    string authorUsername;
    string date;
};