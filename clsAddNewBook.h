#pragma once
#include <iostream>

#include "clsBook.h"
#include "ImportantFiles/clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsAddNewBook : protected clsScreen
{
private:
    static void _PrintBook(clsBook Book) {
        cout << "\n______________Book Card_________________:-";
        cout << "\n---------------------------------";
        cout << "\nBook ID : " << Book.GetBookID();
        cout << "\nTitle   : " << Book.GetTitle();
        cout << "\nAuthor  : " << Book.GetAuthor();
        cout << "\nCopies  : " << Book.GetBookCopies();
        cout << "\n---------------------------------\n";
    }

    static void _ReadBookInfo(clsBook& Book) {
        cout << "\nEnter Book Title : ";
        Book.SetTitle(clsInputValidate::ReadString());

        cout << "\nEnter Book Author : ";
        Book.SetAuthor(clsInputValidate::ReadString());

        cout << "\nEnter Book Copies : ";
        Book.SetBookCopies(clsInputValidate::ReadIntNumber());
    }

public:
    static void ShowAddNewBookScreen() {
        system("cls");
        _DrawScreenHeader("\t\t   Add New Book Screen");

        cout << "\nPlease Enter Book ID : ";
        int BookID = clsInputValidate::ReadIntNumber();

        while (clsBook::IsBookExist(BookID))
        {
            cout << "\nBook ID Already Exists, Please Try Again : ";
            BookID = clsInputValidate::ReadIntNumber();
        }

        clsBook NewBook = clsBook::GetEmptyBookObject(BookID);

        _ReadBookInfo(NewBook);
        NewBook.Save();

        cout << "\nBook Added Successfully :-)\n";
        _PrintBook(NewBook);
    }
};