#pragma once
#include <iostream>
#include <iomanip>

#include "clsMember.h"
#include "clsBook.h"
#include "ImportantFiles/clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsReturningBook : protected clsScreen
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

    static void _PrintBorrowedBooks(clsMember Member) {
        for (int i = 0; i < 15; i++)
        {
            int BookID = Member.GetBorrowedBook(i);
            if (BookID == 0) continue;

            clsBook Book = clsBook::Find(BookID);
            cout << "  [" << BookID << "] "
                << (Book.IsEmpty() ? "(unknown book)" : Book.GetTitle()) << "\n";
        }
    }

public:
    static void ShowReturningBookScreen() {
        system("cls");
        _DrawScreenHeader("\t\t  Returning Book Screen");

        cout << "\nPlease Enter Member ID : ";
        int MemberId = clsInputValidate::ReadIntNumber();

        while (!clsMember::IsMemberExist(MemberId))
        {
            cout << "\nMember ID Is NoT Exists, Please Try Again : ";
            MemberId = clsInputValidate::ReadIntNumber();
        }

        clsMember Member = clsMember::Find(MemberId);
        _PrintMember(Member);

        if (Member.GetBorrowedCount() == 0)
        {
            cout << "\nThis member has no borrowed books.\n";
            return;
        }

        cout << "\nBorrowed books:\n";
        _PrintBorrowedBooks(Member);

        cout << "\nHow many books do you want to return : ";
        int Number = clsInputValidate::ReadIntNumberBetween(1, Member.GetBorrowedCount());

        int Returned = 0;
        for (int i = 1; i <= Number; i++)
        {
            cout << "\nEnter Book ID : " << i << " : ";
            int BookID = clsInputValidate::ReadIntNumber();

            if (Member.ReturnBook(BookID))
            {
                clsBook Book = clsBook::Find(BookID);
                if (!Book.IsEmpty())
                {
                    Book.SetBookCopies(Book.GetBookCopies() + 1);
                    Book.Save();
                }
                Returned++;
            }
            else
            {
                cout << "This member did not borrow book " << BookID << ".\n";
            }
        }

        Member.Save();
        cout << "\n" << Returned << " book(s) returned successfully :-)\n";

    }

};
