#pragma once
#include <iostream>

#include "clsScreen.h"

using namespace std;

class clsSaveDataAndExit : protected clsScreen
{
public:
    static void ShowEndScreen() {
        system("cls");
        _DrawScreenHeader("\t\t\tEnd Screen");

        cout << "\n\n\t\t\t\t\t\t  Data Saved And Program End :-)\n\n";
    }
    
};