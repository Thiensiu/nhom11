#include "course-information.h"
#include "function.h"
#include <algorithm> 
#include <iomanip>
void displayCourseList(const vector<Course>& courses) {
    if (courses.empty()) {
        cout << "No courses found matching criteria.\n";
        return;
    }
    cout << left << setw(10) << "ID"
        << setw(20) << "Name"
        << setw(15) << "Instructor"
        << setw(30) << "Schedule (Day | Time)"
        << setw(10) << "Credits"
        << setw(15) << "Prereqs"
        << "Slots\n";
    cout << "------------------------------------------------------------------------------------------------------------------------\n";
    for (const auto& course : courses) {
        cout << left << setw(10) << course.courseID
            << setw(20) << course.courseName.substr(0, 19)
            << setw(15) << course.InstructorUsername
            << setw(30) << course.schedule
            << setw(10) << course.credits;
        string prereqStr;
        if (course.prerequisites.empty()) {
            prereqStr = "N/A";
        }
        else {
            for (size_t i = 0; i < course.prerequisites.size(); ++i) {
                prereqStr += course.prerequisites[i] + (i == course.prerequisites.size() - 1 ? "" : ",");
            }
        }
        cout << setw(15) << prereqStr;
        cout << course.currentStudents << "/" << course.maxStudents << "\n";
    }
}
void viewAllCourses() {
    cout << "------------------------------------------------------All Courses------------------------------------------------------\n";
    displayCourseList(allCourses);
}
void searchCourses() {
    cout << "------------------------------------------------------Search Courses------------------------------------------------------\n";
    cout << "Enter keyword to search by Course Name: ";
    string keyword;
    cin.ignore();
    getline(cin, keyword);
    std::transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);
    vector<Course> results;
    for (const auto& course : allCourses) {
        string courseNameLower = course.courseName;
        std::transform(courseNameLower.begin(), courseNameLower.end(), courseNameLower.begin(), ::tolower);

        if (courseNameLower.find(keyword) != string::npos) {
            results.push_back(course);
        }
    }
    cout << "Search results for '" << keyword << "':\n";
    displayCourseList(results);
}
bool compareByName(const Course& a, const Course& b) {
    return a.courseName < b.courseName;
}
bool compareByCredits(const Course& a, const Course& b) {
    return a.credits < b.credits;
}
void sortCourses() {
    cout << "------------------------------------------------------Sort Courses------------------------------------------------------\n";
    cout << "Sort by:\n";
    cout << "1. Course Name (A-Z)\n";
    cout << "2. Credits (Lowest to Highest)\n";
    cout << "Select an option: ";
    int choice;
    cin >> choice;
    vector<Course> sortedList = allCourses;
    switch (choice) {
    case 1:
        std::sort(sortedList.begin(), sortedList.end(), compareByName);
        cout << "Courses sorted by Name:\n";
        break;
    case 2:
        std::sort(sortedList.begin(), sortedList.end(), compareByCredits);
        cout << "Courses sorted by Credits:\n";
        break;
    default:
        cout << "Invalid choice. Returning.\n";
        return;
    }
    displayCourseList(sortedList);
}
void viewSchedule(User& user) {
    cout << "------------------------------------------------------Schedule------------------------------------------------------\n";
    cout << "Schedule for " << user.fullname << ":\n";
    cout << left << setw(10) << "ID" << setw(35) << "Course Name" << "Time & Day\n";
    cout << "----------------------------------------------------------------------\n";
    for (const auto& reg : allRegistrations) {
        if (reg.studentUsername == user.username) {
            for (const auto& course : allCourses) {
                if (course.courseID == reg.courseID) {
                    cout << left << setw(10) << course.courseID
                        << setw(35) << course.courseName
                        << course.schedule << "\n";
                }
            }
        }
    }
}
void viewRegisteredCourses(User& user) {
    cout << "------------------------------------------------------Registered Courses------------------------------------------------------\n";
    cout << "Registered Courses for " << user.fullname << ":\n";
    bool found = false;
    for (const auto& reg : allRegistrations) {
        if (reg.studentUsername == user.username) {
            for (const auto& course : allCourses) {
                if (course.courseID == reg.courseID) {
                    cout << course.courseID << " - " << course.courseName << "\n";
                    found = true;
                }
            }
        }
    }
    if (!found) {
        cout << "No courses registered.\n";
    }
}
void viewMyCourses(User& instructor) {
    cout << "------------------------------------------------------My Courses------------------------------------------------------\n";
    cout << "Courses taught by " << instructor.fullname << ":\n";
    bool found = false;
    cout << left << setw(10) << "ID" << setw(20) << "Name" << setw(30) << "Schedule" << "Students\n";
    for (const auto& course : allCourses) {
        if (course.InstructorUsername == instructor.username) {
            cout << left << setw(10) << course.courseID
                << setw(20) << course.courseName
                << setw(30) << course.schedule
                << "(" << course.currentStudents << "/" << course.maxStudents << ")\n";
            found = true;
        }
    }
    if (!found) {
        cout << "You are not assigned to any courses.\n";
    }
}