#pragma once
#include <iostream>
#include <iomanip>

#include "clsScreen.h"
#include "ImportantFiles/clsInputValidate.h"
#include "clsAddNewBook.h"
#include "clsShowBookList.h"
#include "clsAddNewMemeberScreen.h"
#include "clsBorrowBook.h"
#include "clsReturningBook.h"
#include "clsBorrowedBookForMember.h"
#include "clsSaveDataAndExit.h"

using namespace std;

class clsMainMenuScreen : protected clsScreen
{
private:
    enum enMenueOptions {eAddNewBook = 1, eBookList = 2, eAddNewMemeber = 3, eBorrowBook = 4,
    eReturningBooks = 5, eShowBorrowBooksForMember = 6, eSaveDataAndExit = 7};

    static short _ReadMainMenueOption() {
        cout << setw(37) << left << "" << "Choose What Do You Want To Do From (1 to 7) : ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 7);
        return Choice;
    }

    static void _GoBackToMainMenue() {
        cout << "\nPress any key to go back to Main Menue...\n";
        system("pause>0");
        ShowMainMenueScreen();
    }

    static void _ShowAddNewBookScreen() {
        clsAddNewBook::ShowAddNewBookScreen();
    }

    static void _ShowBookListScreen() {
        clsShowBookList::ShowBookListScreen();
    }

    static void _ShowAddNewMemeberScreen() {
        clsAddNewMemeberScreen::ShowAddNewMemeberScreen();
    }

    static void _ShowBorrowBookScreen() {
        clsBorrowBook::ShowBorrowBookScreen();
    }

    static void _ShowReturningBookScreen() {
        clsReturningBook::ShowReturningBookScreen();
    }

    static void _ShowShowBorrowBookForMemberMenue() {
        clsBorrowedBookForMember::ShowBorrowedBookForMember();
    }

    static void _ShowSaveDataAndExitMenue() {
        clsSaveDataAndExit::ShowEndScreen();
    }

    static void _PerformMainMenueObtion(enMenueOptions MainMenueOption) {
        switch (MainMenueOption)
        {
        case enMenueOptions::eAddNewBook:
            system("cls");
            _ShowAddNewBookScreen();
            _GoBackToMainMenue();
            break;

        case enMenueOptions::eBookList:
            system("cls");
            _ShowBookListScreen();
            _GoBackToMainMenue();
            break;

        case enMenueOptions::eAddNewMemeber:
            system("cls");
            _ShowAddNewMemeberScreen();
            _GoBackToMainMenue();
            break;

        case enMenueOptions::eBorrowBook:
            system("cls");
            _ShowBorrowBookScreen();
            _GoBackToMainMenue();
            break;

        case enMenueOptions::eReturningBooks:
            system("cls");
            _ShowReturningBookScreen();
            _GoBackToMainMenue();
            break;

        case enMenueOptions::eShowBorrowBooksForMember:
            system("cls");
            _ShowShowBorrowBookForMemberMenue();
            _GoBackToMainMenue();
            break;

        case enMenueOptions::eSaveDataAndExit:
            system("cls");
            _ShowSaveDataAndExitMenue();
            break;
    
        }
    }

public:

    static void ShowMainMenueScreen() {
        system("cls");
        _DrawScreenHeader("\t\t    Main Menue Screen");

        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t\t\t    Main Menue Options\n";
        cout << setw(37) << left << "" << "\t========================================================\n";
        cout << setw(37) << left << "" << "\t[1] Add New Book.\n";
        cout << setw(37) << left << "" << "\t[2] Show Book List.\n";
        cout << setw(37) << left << "" << "\t[3] Add New Memeber.\n";
        cout << setw(37) << left << "" << "\t[4] Borrow Book.\n";
        cout << setw(37) << left << "" << "\t[5] Returning Books.\n";
        cout << setw(37) << left << "" << "\t[6] List Of Borrowed Books For Member.\n";
        cout << setw(37) << left << "" << "\t[7] Save Data And Exit.\n";
        cout << setw(37) << left << "" << "\t========================================================\n";

        cout <<"\t";
        _PerformMainMenueObtion((enMenueOptions)_ReadMainMenueOption());
    }

};