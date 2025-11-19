#include<iostream>
#include "menu.h"
#include "function.h"
#include "login.h" 
using namespace std;
int main() {
	loadData();
	bool running = true;
	while (running) {
		cout << "\n---Course Registration System---\n";
		cout << "1. Login\n";
		cout << "2. Forgot Password\n";
		cout << "0. Exit\n";
		cout << "Select an option: ";
		int choice;
		cin >> choice;
		if (choice == 1) {
			User currentUser = login();
			if (currentUser.role == "admin") {
				showAdminMenu(currentUser);
				logout(currentUser);
			}
			else if (currentUser.role == "instructor") {
				showInstructorMenu(currentUser);
				logout(currentUser);
			}
			else if (currentUser.role == "student") {
				showStudentMenu(currentUser);
				logout(currentUser);
			}
			else if (currentUser.username.empty()) {
				cout << "Login failed. Retrying...\n";
			}
			else {
				cout << "Unknown role. Logging out.\n";
				logout(currentUser);
			}
		}
		else if (choice == 2) {
			forgotPassword();
		}
		else if (choice == 0) {
			running = false;
		}
		else {
			cout << "Invalid option.\n";
		}
	}
	saveData();
	return 0;
}