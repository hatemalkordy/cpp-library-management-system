#pragma once
#include <iostream>
#include <vector>
#include <fstream>

#include "ImportantFiles/clsUtil.h"
#include "ImportantFiles/clsString.h"

using namespace std;

class clsMember
{
private:
    bool _IsEmpty = false;
    string _FallName;
    int _MemberID;
    string _Password;
    int _Kind = 0; 

    static const int MAX_SLOTS = 15;
    int _borrowedBooks[MAX_SLOTS] = {};

    static clsMember _ConvertLineToUserObject(string Line, string seperator = "#//#") {
        vector <string> v = clsString::Split(Line, seperator);

        if (v.size() < 4)
            return GetEmptyMemberObject();

        clsMember Member(v[0], stoi(v[1]), clsUtil::DecryptText(v[2]), stoi(v[3]));

        for (size_t i = 4; i < v.size() && i - 4 < MAX_SLOTS; i++)
            if (v[i] != "")
                Member._borrowedBooks[i - 4] = stoi(v[i]);

        return Member;
    }

    static string _ConvertUserObjectToLine(clsMember User, string seperator = "#//#") {
        string Line = User.GetFallName() + seperator
            + to_string(User.GetMemberID()) + seperator
            + clsUtil::EncryptText(User.GetPassword()) + seperator
            + to_string(User._Kind);

        for (int i = 0; i < MAX_SLOTS; i++)
            Line += seperator + to_string(User._borrowedBooks[i]);

        return Line;
    }

    static vector <clsMember> _LoadUsersDataFromFile() {
        vector <clsMember> vUsers;

        fstream MyFile;
        MyFile.open("UserData.txt", ios::in);

        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                if (line != "")
                {
                    clsMember User = _ConvertLineToUserObject(line);
                    if (!User.IsEmpty())
                        vUsers.push_back(User);
                }
            }
            MyFile.close();
        }

        return vUsers;
    }

    static void _SaveUsersDataToFile(vector <clsMember> vUsers) {
        fstream MyFile;
        MyFile.open("UserData.txt", ios::out);

        string DataLine;
        if (MyFile.is_open())
        {
            for (clsMember U : vUsers)
            {
                DataLine = _ConvertUserObjectToLine(U);
                MyFile << DataLine << endl;
            }
            MyFile.close();
        }
    }

    void _AddDataLineToFile(string stDataLine) {
        fstream MyFile;

        MyFile.open("UserData.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    void _AddNew() {
        _AddDataLineToFile(_ConvertUserObjectToLine(*this));
    }

public:

    clsMember(string FallName, int MemberID, string Password, int Kind = 0) {
        _FallName = FallName;
        _MemberID = MemberID;
        _Password = Password;
        _Kind = Kind;
    }

    static clsMember GetEmptyMemberObject(int MemberID = 0) {
        clsMember Member("", MemberID, "", 0);
        Member._IsEmpty = true;
        return Member;
    }

    int GetMaxBooks()  { return (_Kind == 1) ? 15 : 5; }
    int GetKind()      { return _Kind; }
    string GetKindName() { return (_Kind == 1) ? "Premium" : "Regular"; }

    bool HasBook(int BookID) {
        for (int i = 0; i < MAX_SLOTS; i++)
            if (_borrowedBooks[i] == BookID) return true;

        return false;
    }

    bool IsEmpty() {
        return _IsEmpty;
    }

    void SetFallName(string FallName) {
        _FallName = FallName;
    }
    string GetFallName() {
        return _FallName;
    }

    // Just For Lock you Can't Adjust It.
    int GetMemberID() {
        return _MemberID;
    }

    void SetPassword(string Password) {
        _Password = Password;
    }
    string GetPassword() {
        return _Password;
    }

    static bool IsMemberExist(int MemberID) {
        return !Find(MemberID).IsEmpty();
    }

    static clsMember Find(int MemberID) {
        fstream MyFile;
        MyFile.open("UserData.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                    continue;

                clsMember Member = _ConvertLineToUserObject(Line);
                if (!Member.IsEmpty() && Member.GetMemberID() == MemberID)
                {
                    MyFile.close();
                    return Member;
                }
            }
            MyFile.close();
        }
        return GetEmptyMemberObject();
    }

    static clsMember Find(int MemberID, string Password) {
        fstream MyFile;
        MyFile.open("UserData.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (Line == "")
                    continue;

                clsMember Member = _ConvertLineToUserObject(Line);
                if (!Member.IsEmpty() && Member.GetMemberID() == MemberID && Member.GetPassword() == Password)
                {
                    MyFile.close();
                    return Member;
                }
            }
            MyFile.close();
        }
        return GetEmptyMemberObject();
    }

    static vector <clsMember> GetUsersList() {
        return _LoadUsersDataFromFile();
    }

    bool BorrowBook(int BookID) {
        if (HasBook(BookID)) return false;
        if (GetBorrowedCount() >= GetMaxBooks()) return false;

        for (int i = 0; i < MAX_SLOTS; i++)
            if (_borrowedBooks[i] == 0) { _borrowedBooks[i] = BookID; return true; }
        return false;
    }

    bool ReturnBook(int BookID) {
        for (int i = 0; i < MAX_SLOTS; i++)
            if (_borrowedBooks[i] == BookID) { _borrowedBooks[i] = 0; return true; }
        return false;
    }

    int GetBorrowedCount() {
        int c = 0;
        for (int i = 0; i < MAX_SLOTS; i++) if (_borrowedBooks[i] != 0) c++;
        return c;
    }

    int GetBorrowedBook(int index) {
        return (index >= 0 && index < MAX_SLOTS) ? _borrowedBooks[index] : 0;
    }

    void Save() {
        vector <clsMember> vUsers = _LoadUsersDataFromFile();
        for (clsMember& U : vUsers)
        {
            if (U.GetMemberID() == _MemberID)
            {
                U = *this;
                _SaveUsersDataToFile(vUsers);
                return;
            }
        }
        _AddNew();
    }

};

class clsPremiumMember : public clsMember
{
public:
    clsPremiumMember(string FallName, int MemberID, string Password)
        : clsMember(FallName, MemberID, Password, 1) {}
};