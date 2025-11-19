#include"login.h"
#include<iomanip>
#include "function.h"
#include<algorithm>
#include<string>
User login() {
	cout << "------------------------------------------------------Login------------------------------------------------------\n";
	string username;
	string password;
	cout << "Username: ";
	cin >> username;
	cout << "Password: ";
	cin >> password;
	for (auto& user : allUsers) {
		if (user.username == username && user.password == password) {
			cout << "Login successful. Welcome, " << user.fullname << "!\n";
			return user;
		}
	}
	cout << "Login failed. Invalid username or password.\n";
	return User();
}
void logout(User& user) {
	cout << "User " << user.username << " logged out successfully.\n";
	user = User();
}
void viewProfile(User& user) {
	cout << "------------------------------------------------------Profile------------------------------------------------------\n";
	if (user.role == "student") {
		cout << left << setw(15) << "Student ID:" << user.studentID << "\n";
	}
	cout << left << setw(15) << "Username:" << user.username << "\n";
	cout << left << setw(15) << "Full Name:" << user.fullname << "\n";
	cout << left << setw(15) << "Role:" << user.role << "\n";
	cout << left << setw(15) << "Email:" << user.email << "\n";
	cout << left << setw(15) << "Gender:" << user.gender << "\n";
	cout << left << setw(15) << "Date of Birth:" << user.dob << "\n";
}
void updateProfile(User& user) {
	cout << "------------------------------------------------------Update Profile------------------------------------------------------\n";
	cout << "1. Update Email\n";
	cout << "2. Update Date of Birth\n";
	cout << "3. Update Gender\n";
	cout << "Select field to update (or 0 to cancel): ";
	int choice;
	cin >> choice;
	cin.ignore();
	switch (choice) {
	case 1:
		cout << "Current Email: " << user.email << "\n";
		cout << "Enter new Email: ";
		getline(cin, user.email);
		cout << "Email updated successfully.\n";
		break;
	case 2:
		cout << "Current Date of Birth: " << user.dob << "\n";
		cout << "Enter new Date of Birth (YYYY-MM-DD): ";
		getline(cin, user.dob);
		cout << "Date of Birth updated successfully.\n";
		break;
	case 3:
		cout << "Current Gender: " << user.gender << "\n";
		cout << "Enter new Gender: ";
		getline(cin, user.gender);
		cout << "Gender updated successfully.\n";
		break;
	default:
		cout << "Update canceled.\n";
		break;
	}
}
void forgotPassword() {
	cout << "------------------------------------------------------Forgot Password------------------------------------------------------\n";
	cout << "Enter your Username: ";
	string username;
	cin >> username;
	cout << "Enter your registered Email: ";
	string email;
	cin >> email;

	for (auto& user : allUsers) {
		if (user.username == username && user.email == email) {
			cout << "User verified. A confirmation code is (simulated) sent to " << email << "\n";
			cout << "Enter new password: ";
			string newPassword;
			cin >> newPassword;
			user.password = newPassword;
			cout << "Password updated successfully. Please login again.\n";
			return;
		}
	}
	cout << "Username or Email not found or do not match. Please try again.\n";
}
void manageUserAccounts() {
	cout << "------------------------------------------------------Manage User Accounts------------------------------------------------------\n";
	cout << "1.View All Users\n";
	cout << "2.Add User\n";
	cout << "3.Delete User\n";
	cout << "choice: ";
	int choice;
	cin >> choice;
	switch (choice) {
	case 1:
		cout << "All Users:\n";
		for (const auto& user : allUsers) {
			cout << "Username: " << user.username
				<< ", Name: " << user.fullname
				<< ", Role: " << user.role;

			if (user.role == "student") {
				cout << ", MSSV: " << user.studentID;
			}
			cout << "\n";
		}
		break;
	case 2:
	{
		User newUser;
		cout << "Enter Username: ";
		cin >> newUser.username;
		cout << "Enter Full Name: ";
		cin.ignore();
		getline(cin, newUser.fullname);
		cout << "Enter Role (admin/instructor/student): ";
		cin >> newUser.role;
		if (newUser.role == "student") {
			cout << "Enter Student ID: ";
			cin >> newUser.studentID;
		}
		else {
			newUser.studentID = "N/A";
		}
		cout << "Enter Password: ";
		cin >> newUser.password;
		cout << "Enter Email: ";
		cin >> newUser.email;
		newUser.dob = "2000-01-01";
		newUser.gender = "Unknown";
		allUsers.push_back(newUser);
		cout << "User added successfully.\n";
		break;
	}
	case 3:
	{
		string delUsername;
		cout << "Enter Username to delete: ";
		cin >> delUsername;
		auto it = std::remove_if(allUsers.begin(), allUsers.end(),
			[&delUsername](const User& user) { return user.username == delUsername; });
		if (it != allUsers.end()) {
			allUsers.erase(it, allUsers.end());
			cout << "User deleted successfully.\n";
		}
		else {
			cout << "User not found.\n";
		}
		break;
	}
	default:
		cout << "Invalid option. Please try again.\n";
	}
}