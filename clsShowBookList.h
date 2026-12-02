#pragma once
#include <iostream>
#include <iomanip>

#include "clsBook.h"
#include "clsScreen.h"

using namespace std;

class clsShowBookList : protected clsScreen
{
private:
    static void _PrintBook(clsBook Book) {
        cout << "| " << left << setw(15) << Book.GetBookID();
        cout << "| " << left << setw(40) << Book.GetTitle();
        cout << "| " << left << setw(30) << Book.GetAuthor();
        cout << "| " << left << setw(15) << Book.GetBookCopies();
    }

public:
    static void ShowBookListScreen() {
        vector <clsBook> vBook = clsBook::GetBookList();
        string Title = "\t\tBook List Screen";
        string SubTitle = "\t ( " + to_string(vBook.size()) + " ) Book(s)";

        _DrawScreenHeader(Title, SubTitle);

	    cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    
    	cout << "| " << left << setw(15) << "Book ID";
    	cout << "| " << left << setw(40) << "Book Title";
    	cout << "| " << left << setw(30) << "Book Author";
    	cout << "| " << left << setw(15) << "Book Copies";

        cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    
    	if (vBook.size() == 0)
    	{
    		cout << "\t\t\t\tNO Books Available In The System!";
    	} else {
    		for (clsBook Book : vBook)
    		{
    			_PrintBook(Book);
    			cout << endl;
    		}
    	}
    
    	cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    	cout << "\n-------------------------------------------------------------------------------------------------------------------\n";
    	
    }
};