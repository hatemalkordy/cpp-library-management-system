#pragma once
#include <iostream>
#include <iomanip>

#include "clsMember.h"
#include "clsBook.h"
#include "ImportantFiles/clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsBorrowedBookForMember : protected clsScreen
{
public:
    static void ShowBorrowedBookForMember() {
        system("cls");
        _DrawScreenHeader("\t\tShow Borrowed Book For Member");

        cout << "\nEnter Member ID : ";
        clsMember Member = clsMember::Find(clsInputValidate::ReadIntNumber());

        while (Member.IsEmpty())
        {
            cout << "\nMember Not Found, Try Again : ";
            Member = clsMember::Find(clsInputValidate::ReadIntNumber());
        }

        cout << "\nMember   : " << Member.GetFallName() << " (" << Member.GetKindName() << ")";
        cout << "\nBorrowed : " << Member.GetBorrowedCount() << "/" << Member.GetMaxBooks() << "\n";

        cout << "\n" << left << setw(10) << "| Book ID"
             << setw(32) << "| Title"
             << setw(25) << "| Author" << "\n";
        cout << string(65, '-') << "\n";

        if (Member.GetBorrowedCount() == 0)
        {
            cout << "No borrowed books.\n";
            return;
        }

        for (int i = 0; i < 15; i++)
        {
            int BookID = Member.GetBorrowedBook(i);
            if (BookID == 0)
                continue;

            clsBook Book = clsBook::Find(BookID);

            cout << "| " << left << setw(8) << BookID;

            if (Book.IsEmpty())
                cout << "| (book no longer in library)\n";
            else
                cout << "| " << setw(30) << Book.GetTitle()
                     << "| " << setw(23) << Book.GetAuthor() << "\n";
        }
        cout << string(65, '-') << "\n";
    }
};