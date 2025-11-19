#include "menu.h"
#include <iostream>
#include "function.h"
#include "login.h"
#include "course-information.h"
#include "Register.h"
#include "Manage-courses.h"
#include "notification.h" 
using namespace std;
void showAdminMenu(User& admin) {
	bool stayinmenu = true;
	while (stayinmenu) {
		cout << "\n---Admin Menu for " << admin.fullname << "---\n";
		cout << "1. Manage Users\n";
		cout << "2. Manage Courses\n";
		cout << "3. Manage Notifications\n";
		cout << "4. View Reports (Not Implemented)\n";
		cout << "5. View My Profile\n";
		cout << "6. Logout\n";
		cout << "Select an option: ";
		int choice;
		cin >> choice;
		switch (choice) {
		case 1:
			manageUserAccounts();
			break;
		case 2:
		{
			cout << "---Manage Courses Sub-Menu---\n";
			cout << "1. Create New Course\n";
			cout << "2. Edit Existing Course\n";
			cout << "3. Delete Existing Course\n";
			cout << "4. Back\n";
			cout << "Select an option: ";
			int subChoice;
			cin >> subChoice;
			switch (subChoice) {
			case 1: createNewCourse(); break;
			case 2: editExistingCourse(); break;
			case 3: deleteExistingCourse(); break;
			default: cout << "Returning to Admin Menu.\n"; break;
			}
			break;
		}
		case 3:
			manageNotifications(admin);
			break;
		case 4:
			cout << "Viewing Reports... (Not Implemented)\n";
			break;
		case 5:
			viewProfile(admin);
			break;
		case 6:
			stayinmenu = false;
			break;
		default:
			cout << "Invalid option. Please try again.\n";
		}
	}
}
void showInstructorMenu(User& instructor) {
	bool stayinmenu = true;
	while (stayinmenu) {
		cout << "\n---Instructor Menu for " << instructor.fullname << "---\n";
		cout << "1. View My Courses\n";
		cout << "2. Manage Course Content (Not Implemented)\n";
		cout << "3. Grade Students (Not Implemented)\n";
		cout << "4. View My Profile\n";
		cout << "5. Update My Profile\n";
		cout << "6. Logout\n";
		cout << "Select an option: ";
		int choice;
		cin >> choice;
		switch (choice) {
		case 1:
			viewMyCourses(instructor);
			break;
		case 2:
			cout << "Managing Course Content... (Not Implemented)\n";
			break;
		case 3:
			cout << "Grading Students... (Not Implemented)\n";
			break;
		case 4:
			viewProfile(instructor);
			break;
		case 5:
			updateProfile(instructor);
			break;
		case 6:
			stayinmenu = false;
			break;
		default:
			cout << "Invalid option. Please try again.\n";
		}
	}
}
void showStudentMenu(User& student) {
	bool stayinmenu = true;
	while (stayinmenu) {
		cout << "\n---Student Menu for " << student.fullname << "---\n";
		cout << "--- Courses ---\n";
		cout << "1. View All Courses\n";
		cout << "2. Search Courses (by Name)\n";
		cout << "3. Sort Courses (by Name/Credits)\n";
		cout << "4. Register for a Course\n";
		cout << "5. View My Registered Courses\n";
		cout << "6. Cancel a Registration\n";
		cout << "--- Academic/Finance ---\n";
		cout << "7. View Notifications\n";
		cout << "8. View My Schedule\n";
		cout << "9. View My Tuition\n";
		cout << "--- Account ---\n";
		cout << "10. View My Profile\n";
		cout << "11. Update My Profile\n";
		cout << "12. Logout\n";
		cout << "Select an option: ";
		int choice;
		cin >> choice;
		switch (choice) {
		case 1:
			viewAllCourses();
			break;
		case 2:
			searchCourses();
			break;
		case 3:
			sortCourses();
			break;
		case 4:
			registerForCourse(student);
			break;
		case 5:
			viewRegisteredCourses(student);
			break;
		case 6:
			cancelRegistration(student);
			break;
		case 7:
			viewNotifications();
			break;
		case 8:
			viewSchedule(student);
			break;
		case 9:
			viewTuition(student);
			break;
		case 10:
			viewProfile(student);
			break;
		case 11:
			updateProfile(student);
			break;
		case 12:
			stayinmenu = false;
			break;
		default:
			cout << "Invalid option. Please try again.\n";
		}
	}
}