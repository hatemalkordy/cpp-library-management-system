#pragma once
#include <iostream>

#include "ImportantFiles/clsDate.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "") {
        cout << "\t\t\t\t\t________________________________________________________\t\t\t\t\t\n";
        cout << "\n\t\t\t\t\t" << Title;
    
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t\t" << SubTitle;
        }
    
        cout << "\n\t\t\t\t\t________________________________________________________\n\n";
        cout << "\t\t\t\t\tStudent: Hatem Alkurdi  |  Student Number: 0162012511130\n";
        cout << "\t\t\t\t\tDate: " << clsDate::DateToString(clsDate()) << "\n\n";
    }    

};