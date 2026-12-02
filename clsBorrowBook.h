#pragma once
#include <iostream>

#include "clsMember.h"
#include "clsBook.h"
#include "ImportantFiles/clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsBorrowBook : protected clsScreen
{
private:
    static void _PrintMember(clsMember Member) {
        cout << "\n______________Member Card_________________:-";
        cout << "\n---------------------------------";
        cout << "\nMember ID : " << Member.GetMemberID();
        cout << "\nName      : " << Member.GetFallName();
        cout << "\nType      : " << Member.GetKindName();
        cout << "\nBorrowed  : " << Member.GetBorrowedCount() << "/" << Member.GetMaxBooks();
        cout << "\n---------------------------------\n";
    }

public:
    static void ShowBorrowBookScreen() {
        system("cls");
        _DrawScreenHeader("\t\t   Borrow Book Screen");

        cout << "\nPlease Enter Member ID : ";
        int MemberID = clsInputValidate::ReadIntNumber();

        while (!clsMember::IsMemberExist(MemberID))
        {
            cout << "\nMember Not Found, Please Try Again : ";
            MemberID = clsInputValidate::ReadIntNumber();
        }

        clsMember Member = clsMember::Find(MemberID);
        _PrintMember(Member);

        cout << "\nPlease Enter Book ID : ";
        int BookID = clsInputValidate::ReadIntNumber();

        while (!clsBook::IsBookExist(BookID))
        {
            cout << "\nBook Not Found, Please Try Again : ";
            BookID = clsInputValidate::ReadIntNumber();
        }

        clsBook Book = clsBook::Find(BookID);

        if (Book.GetBookCopies() <= 0)
        {
            cout << "\nNo copies available for this book!\n";
        }
        else if (Member.HasBook(BookID))
        {
            cout << "\nThis member already borrowed this book!\n";
        }
        else if (Member.GetBorrowedCount() >= Member.GetMaxBooks())
        {
            cout << "\nLimit reached (" << Member.GetMaxBooks()
                 << " books for " << Member.GetKindName() << " member)!\n";
        }
        else if (Member.BorrowBook(BookID))
        {
            Book.SetBookCopies(Book.GetBookCopies() - 1);
            Member.Save();
            Book.Save();

            cout << "\n\"" << Book.GetTitle() << "\" Borrowed Successfully :-)";
            cout << "\nBorrowed : " << Member.GetBorrowedCount()
                 << "/" << Member.GetMaxBooks() << "\n";
        }
    }
};