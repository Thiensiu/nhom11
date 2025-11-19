#include "Manage-courses.h"
#include "function.h"
#include <sstream>
#include <vector>
#include <string>
int countSessions(string days) {
    int count = 1;
    if (days.empty()) return 0;
    for (char c : days) {
        if (c == ',') count++;
    }
    return count;
}
vector<string> getPrereqsFromInput() {
    vector<string> prereqs;
    string line;
    getline(cin, line);
    if (line.empty() || line == "N/A") {
        return prereqs;
    }
    stringstream ss(line);
    string prereqID;
    while (getline(ss, prereqID, ',')) {
        prereqs.push_back(prereqID);
    }
    return prereqs;
}
void createNewCourse() {
    cout << "------------------------------------------------------Add Course------------------------------------------------------\n";
    Course newCourse;
    cout << "Enter Course ID: ";
    cin >> newCourse.courseID;
    cout << "Enter Course Name: ";
    cin.ignore();
    getline(cin, newCourse.courseName);
    cout << "Enter Instructor Username: ";
    cin >> newCourse.InstructorUsername;
    cin.ignore(); 
    string days, startT, endT;
    cout << "--- Schedule Details ---\n";
    cout << "Enter Days of Week (e.g., Mon,Wed,Fri): ";
    getline(cin, days);
    cout << "Enter Start Time (e.g., 07:30): ";
    cin >> startT;
    cout << "Enter End Time (e.g., 09:30): ";
    cin >> endT;
    newCourse.schedule = days + " | " + startT + "-" + endT;
    cout << "Sessions per week: " << countSessions(days) << "\n";
    cout << "Enter Credits: ";
    cin >> newCourse.credits;
    cout << "Enter Max Students: ";
    cin >> newCourse.maxStudents;
    newCourse.currentStudents = 0;
    cout << "Enter Prerequisite Course IDs (separated by comma, or N/A): ";
    cin.ignore();
    newCourse.prerequisites = getPrereqsFromInput();
    allCourses.push_back(newCourse);
    cout << "Course " << newCourse.courseID << " added successfully.\n";
}
void editExistingCourse() {
    cout << "------------------------------------------------------Edit Course------------------------------------------------------\n";
    cout << "Enter Course ID to edit: ";
    string courseID;
    cin >> courseID;
    for (auto& course : allCourses) {
        if (course.courseID == courseID) {
            cout << "Editing Course: " << course.courseID << " - " << course.courseName << "\n";

            cout << "Enter new Course Name (current: " << course.courseName << "): ";
            cin.ignore();
            getline(cin, course.courseName);

            cout << "Enter new Instructor Username (current: " << course.InstructorUsername << "): ";
            cin >> course.InstructorUsername;

            cout << "Current Schedule: " << course.schedule << "\n";
            cout << "Do you want to change schedule? (1: Yes, 0: No): ";
            int changeSch;
            cin >> changeSch;
            if (changeSch == 1) {
                cin.ignore();
                string days, startT, endT;
                cout << "Enter New Days (e.g., Tue,Thu): ";
                getline(cin, days);
                cout << "Enter New Start Time: ";
                cin >> startT;
                cout << "Enter New End Time: ";
                cin >> endT;
                course.schedule = days + " | " + startT + "-" + endT;
            }
            cout << "Enter new Credits (current: " << course.credits << "): ";
            cin >> course.credits;
            cout << "Enter new Max Students (current: " << course.maxStudents << "): ";
            cin >> course.maxStudents;
            cout << "Enter new Prerequisite Course IDs (separated by comma, or N/A): ";
            cin.ignore();
            course.prerequisites = getPrereqsFromInput();
            cout << "Course " << course.courseID << " updated successfully.\n";
            return;
        }
    }
    cout << "Course ID " << courseID << " not found.\n";
}
void deleteExistingCourse() {
    cout << "------------------------------------------------------Delete Course------------------------------------------------------\n";
    cout << "Enter Course ID to delete: ";
    string courseID;
    cin >> courseID;
    auto it = std::remove_if(allCourses.begin(), allCourses.end(),
        [&](const Course& course) {
            return course.courseID == courseID;
        });
    if (it == allCourses.end()) {
        cout << "Course ID " << courseID << " not found.\n";
        return;
    }
    allCourses.erase(it, allCourses.end());
    cout << "Course " << courseID << " deleted successfully.\n";
}