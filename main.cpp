#include <iostream>

#include "clsWelcomeScreen.h"
#include "clsMainMenuScreen.h"

using namespace std;

int main() {
    clsWelcomeScreen* Screen1 = new clsRegularWelcome();
    Screen1->Show();
    cout << "\n\n\t\t\t\t\t\t  Press any key to go to the main menu...";
    system("pause>0");
    system("cls");
    delete Screen1;

    clsMainMenuScreen::ShowMainMenueScreen();

    return 0;
}