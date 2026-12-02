#pragma once
#include <iostream>
#include "clsScreen.h"

using namespace std;

class clsWelcomeScreen : protected clsScreen
{
public:
    virtual string GetTitle()   { return "Welcome To Library System"; }
    virtual string GetMessage() { return "You can borrow up to 5 books."; }

    virtual void Show() {
        _DrawScreenHeader("\t\t" + GetTitle());
        cout << "\n\t\t\t\t\t" << GetMessage() << "\n\n";
    }

    virtual ~clsWelcomeScreen() {}
};

class clsRegularWelcome : public clsWelcomeScreen
{
public:
    string GetTitle() override   { return "Welcome Regular Member"; }
    string GetMessage() override { return "You can borrow up to 5 books."; }
};

class clsPremiumWelcome : public clsWelcomeScreen
{
public:
    string GetTitle() override   { return "Welcome Premium Member"; }
    string GetMessage() override { return "You can borrow up to 15 books."; }
};