#pragma once
#include "data.h"
#include <vector>
extern std::vector<User> allUsers;
extern std::vector<Course> allCourses;
extern std::vector<Registration> allRegistrations;
extern std::vector<Notification> allNotifications;
void loadData();
void saveData();
void loadUsersFromFile();
void saveUsersToFile();
void loadCoursesFromFile();
void saveCoursesToFile();
void loadRegistrationsFromFile();
void saveRegistrationsToFile();