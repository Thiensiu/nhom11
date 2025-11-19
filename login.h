#pragma once
#include<iostream>
#include "data.h"
using namespace std;
User login();
void logout(User& user);
void viewProfile(User& user);
void updateProfile(User& user);
void forgotPassword();
void manageUserAccounts();