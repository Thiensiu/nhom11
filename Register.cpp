#include"Register.h"
#include "function.h"
#include "course-information.h"
#include<algorithm>
const double TUITION_PER_CREDIT = 500000;
bool checkPrerequisites(User& student, const Course& course) {
    if (course.prerequisites.empty()) {
        return true; 
    }
    cout << "Checking prerequisites for " << course.courseID << "...\n";
    for (const string& preReqID : course.prerequisites) {
        bool found = false;
        for (const auto& reg : allRegistrations) {
            if (reg.studentUsername == student.username && reg.courseID == preReqID) {
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Error: Prerequisite course " << preReqID << " not completed.\n";
            return false;
        }
    }
    cout << "Prerequisites OK.\n";
    return true;
}
bool checkScheduleConflict(User& student, const Course& newCourse) {
    cout << "Checking schedule conflicts...\n";
    for (const auto& reg : allRegistrations) {
        if (reg.studentUsername == student.username) {
            for (const auto& registeredCourse : allCourses) {
                if (registeredCourse.courseID == reg.courseID) {
                    if (registeredCourse.schedule == newCourse.schedule) {
                        cout << "Error: Schedule conflict detected with " << registeredCourse.courseID << ".\n";
                        cout << "Both courses are at: " << newCourse.schedule << "\n";
                        return false;
                    }
                }
            }
        }
    }
    cout << "Schedule OK.\n";
    return true;
}
void registerForCourse(User& student) {
    cout << "------------------------------------------------------Register for Course------------------------------------------------------\n";
    viewAllCourses();
    string courseID;
    cout << "Enter Course ID to register: ";
    cin >> courseID;

    Course* targetCourse = nullptr;
    for (auto& course : allCourses) {
        if (course.courseID == courseID) {
            targetCourse = &course;
            break;
        }
    }
    if (targetCourse == nullptr) {
        cout << "Error: Course ID " << courseID << " not found.\n";
        return;
    }
    if (targetCourse->currentStudents >= targetCourse->maxStudents) {
        cout << "Error: Course is full.\n";
        return;
    }
    for (const auto& reg : allRegistrations) {
        if (reg.studentUsername == student.username && reg.courseID == courseID) {
            cout << "Error: You are already registered for this course.\n";
            return;
        }
    }
    if (!checkPrerequisites(student, *targetCourse)) {
        cout << "Registration failed due to prerequisites.\n";
        return;
    }
    if (!checkScheduleConflict(student, *targetCourse)) {
        cout << "Registration failed due to schedule conflict.\n";
        return;
    }
    Registration newReg;
    newReg.studentUsername = student.username;
    newReg.courseID = courseID;
    newReg.score = 0;
    newReg.paymentStatus = "Unpaid";
    allRegistrations.push_back(newReg);
    targetCourse->currentStudents++;

    cout << "Course " << courseID << " registered successfully.\n";
}
void cancelRegistration(User& student) {
    cout << "------------------------------------------------------Cancel Registration------------------------------------------------------\n";
    viewRegisteredCourses(student);
    string courseID;
    cout << "Enter Course ID to cancel registration: ";
    cin >> courseID;
    auto it = std::remove_if(allRegistrations.begin(), allRegistrations.end(),
        [&](const Registration& reg) {
            return reg.studentUsername == student.username && reg.courseID == courseID;
        });
    if (it == allRegistrations.end()) {
        cout << "Error: You are not registered for course ID " << courseID << ".\n";
        return;
    }
    allRegistrations.erase(it, allRegistrations.end());
    for (auto& course : allCourses) {
        if (course.courseID == courseID) {
            course.currentStudents--;
            break;
        }
    }
    cout << "Course " << courseID << " registration canceled successfully.\n";
}
void viewTuition(User& student) {
    cout << "------------------------------------------------------View Tuition------------------------------------------------------\n";
    cout << "Tuition details for " << student.fullname << ":\n";
    int totalCredits = 0;
    double totalTuition = 0;
    bool hasUnpaid = false;
    cout << left << setw(10) << "CourseID" << setw(20) << "Course Name" << setw(10) << "Credits" << setw(15) << "Status\n";
    cout << "-----------------------------------------------------------------\n";
    for (const auto& reg : allRegistrations) {
        if (reg.studentUsername == student.username) {
            for (const auto& course : allCourses) {
                if (course.courseID == reg.courseID) {
                    cout << left << setw(10) << course.courseID
                        << setw(20) << course.courseName
                        << setw(10) << course.credits
                        << setw(15) << reg.paymentStatus << "\n";

                    if (reg.paymentStatus == "Unpaid") {
                        totalCredits += course.credits;
                        hasUnpaid = true;
                    }
                }
            }
        }
    }
    totalTuition = totalCredits * TUITION_PER_CREDIT;
    cout << "-----------------------------------------------------------------\n";
    cout << "Total Credits (Unpaid): " << totalCredits << "\n";
    cout << "Price per credit: " << TUITION_PER_CREDIT << " VND\n";
    cout << "Total Tuition Due: " << totalTuition << " VND\n";
    if (!hasUnpaid) {
        cout << "Payment Status: All courses paid.\n";
    }
    else {
        cout << "Payment Status: " << totalTuition << " VND (Unpaid)\n";
        cout << "Please make payment directly at the school's office.\n";
    }
}