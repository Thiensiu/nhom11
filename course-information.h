#pragma once
#include<iostream>
#include<iomanip>
#include "data.h"
#include <vector> 
using namespace std;
void displayCourseList(const vector<Course>& courses);
void viewAllCourses();
void searchCourses();
void sortCourses();
void viewSchedule(User& user);
void viewRegisteredCourses(User& user);
void viewMyCourses(User& instructor);