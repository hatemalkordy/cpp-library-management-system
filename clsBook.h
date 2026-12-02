#pragma once
#include <iostream>
#include <vector>
#include <fstream>

#include "ImportantFiles/clsString.h"

using namespace std;

class clsBook
{
private:
    bool _IsEmpty = false;
    int _BookID;
    string _Title;
    string _Author;
    int _copies;

    static clsBook _ConvertLineToBookObject(string Line, string seperator = "#//#") {
        vector <string> vBookData = clsString::Split(Line, seperator);

        if (vBookData.size() < 4)
            return GetEmptyBookObject();

        return clsBook(stoi(vBookData[0]), (vBookData[1]), vBookData[2], stoi(vBookData[3]));
    }

    static string _ConvertBookObjectToLine(clsBook Book, string seperator = "#//#") {
        string BookObject = "";

        BookObject += to_string(Book.GetBookID()) + seperator;
        BookObject += Book.GetTitle() + seperator;
        BookObject += Book.GetAuthor() + seperator;
        BookObject += to_string(Book.GetBookCopies());

        return BookObject;
    }

    static vector <clsBook> _LoadBooksDataFromFile() {
        vector <clsBook> vBooks;

        fstream MyFile;
        MyFile.open("BookData.txt", ios::in);

        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                if (line != "")
                {
                    clsBook Book = _ConvertLineToBookObject(line);
                    if (!Book.IsEmpty())
                        vBooks.push_back(Book);
                }
            }
            MyFile.close();
        }

        return vBooks;
    }

    static void _SaveBookDataToFile(vector <clsBook> vBooks) {
        fstream MyFile;
        MyFile.open("BookData.txt", ios::out);

        string DataLine;
        if (MyFile.is_open())
        {
            for (clsBook B : vBooks)
            {
                DataLine = _ConvertBookObjectToLine(B);
                MyFile << DataLine << endl;
            }
            MyFile.close();
        }
    }

    void _AddDataLineToFile(string stDataLine) {
        fstream MyFile;

        MyFile.open("BookData.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    void _AddNew() {
        _AddDataLineToFile(_ConvertBookObjectToLine(*this));
    }

public:

    clsBook(int BookID, string Title, string Author, int copies)  {
        _BookID = BookID;
        _Title = Title;
        _Author = Author;
        _copies = copies;
    }

    bool IsEmpty() {
        return _IsEmpty;
    }

    static clsBook GetEmptyBookObject(int BookID = 0) {
        clsBook Book(BookID, "", "", 0);
        Book._IsEmpty = true;

        return Book;
    }

    void SetBookID(int BookID) {
        _BookID = BookID;
    }
    int GetBookID() {
        return _BookID;
    }

    void SetTitle(string Title) {
        _Title = Title;
    }
    string GetTitle() {
        return _Title;
    }

    void SetAuthor(string Author) {
        _Author = Author;
    }
    string GetAuthor() {
        return _Author;
    }

    void SetBookCopies(int copies) {
        _copies = copies;
    }
    int GetBookCopies() {
        return _copies;
    }

    static bool IsBookExist(int BookID) {
        return !Find(BookID).IsEmpty();
    }

    static clsBook Find(int BookID) {
        fstream MyFile;
        MyFile.open("BookData.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                    continue;

                clsBook Book = _ConvertLineToBookObject(Line);
                if (!Book.IsEmpty() && Book.GetBookID() == BookID)
                {
                    MyFile.close();
                    return Book;
                }
            }
            MyFile.close();
        }
        return GetEmptyBookObject();
    }

    static vector <clsBook> GetBookList() {
        return _LoadBooksDataFromFile();
    }

    void Save() {
        vector <clsBook> vBooks = _LoadBooksDataFromFile();
    
        for (clsBook& B : vBooks)
        {
            if (B.GetBookID() == _BookID)
            {
                B = *this;
                _SaveBookDataToFile(vBooks);
                return;
            }
        }
        _AddNew();
    }

}; 