#pragma once
#include <iostream>

#include "clsMember.h"
#include "ImportantFiles/clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsAddNewMemeberScreen : protected clsScreen
{
private:
    static void _PrintMember(clsMember Member) {
        cout << "\n______________Member Card_________________:-";
        cout << "\n---------------------------------";
        cout << "\nMember ID : " << Member.GetMemberID();
        cout << "\nName      : " << Member.GetFallName();
        cout << "\nType      : " << Member.GetKindName();
        cout << "\n---------------------------------\n";
    }

public:
    static void ShowAddNewMemeberScreen() {
        system("cls");
        _DrawScreenHeader("\t\t   Add New Member Screen");

        cout << "\nPlease Enter Member ID : ";
        int MemberId = clsInputValidate::ReadIntNumber();

        while (clsMember::IsMemberExist(MemberId))
        {
            cout << "\nMember ID Already Exists, Please Try Again : ";
            MemberId = clsInputValidate::ReadIntNumber();
        }

        cout << "\nEnter Name : ";
        string Name = clsInputValidate::ReadString();

        cout << "\nEnter Password : ";
        string Password = clsInputValidate::ReadString();

        cout << "\nMember Type: [1] Regular  [2] Premium : ";
        int Type = clsInputValidate::ReadIntNumberBetween(1, 2);

        clsMember NewMember(Name, MemberId, Password, (Type == 2) ? 1 : 0);

        NewMember.Save();

        cout << "\nMember Added Successfully :-)\n";
        _PrintMember(NewMember);
    }

};