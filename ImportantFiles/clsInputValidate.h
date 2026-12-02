#pragma once
#include <iostream>
#include <string>
#include <limits>

#include "clsDate.h"

using namespace std;

class clsInputValidate
{
public:
    static bool IsNumberBetween(int Number, int From, int To) {
        if (From <= Number && To >= Number)
        {
            return true;
        }
        return false;
    }

    static bool IsNumberBetween(short Number, short From, short To) {
        if (From <= Number && To >= Number)
        {
            return true;
        }
        return false;
    }

    static bool IsNumberBetween(float Number, float From, float To) {
        if (From <= Number && Number <= To)
        {
            return true;
        }
        return false;
    }

    static bool IsNumberBetween(double Number, double From, double To) {
        if (From <= Number && Number <= To)
        {
            return true;
        }
        return false;
    }

    static bool IsDateBetween(clsDate Date, clsDate From, clsDate To) {

        if (clsDate::IsDate1AfterDate2(From, To))
            clsDate::SwapDates(From, To);

        return (clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
        && (clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To));
    }

    static short ReadShortNumber(string ErrorMessage = "Invalid Number, enter again:") {
        short x;
    
        while (!(cin >> x))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        return x;
    }

    static int ReadIntNumber(string ErrorMessage = "Invalid Number, enter again:") {
        int x;
    
        while (!(cin >> x))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        return x;
    }

    static double ReadDblNumber(string ErrorMessage = "Invalid Number, enter again:") {
        double x;
    
        while (!(cin >> x))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        return x;
    }

    static float ReadfloatNumber(string ErrorMessage = "Invalid Number, enter again:") {
        float x;
    
        while (!(cin >> x))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        return x;
    }

    static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "Invalid Number, enter again:")
    {
        short x = ReadIntNumber(ErrorMessage);
    
        while (!IsNumberBetween(x, From, To))
        {
            cout << ErrorMessage;
            x = ReadIntNumber();
        }
        return x;
    }

    static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "Invalid Number, enter again:")
    {
        int x = ReadIntNumber(ErrorMessage);
    
        while (!IsNumberBetween(x, From, To))
        {
            cout << ErrorMessage;
            x = ReadIntNumber();
        }
        return x;
    }

    static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "Invalid Number, enter again:")
    {
        double x = ReadDblNumber(ErrorMessage);
    
        while (!IsNumberBetween(x, From, To))
        {
            cout << ErrorMessage;
            x = ReadDblNumber();
        }
        return x;
    }

    static float ReadFloatNumberBetween(float From, float To, string ErrorMessage = "Invalid Number, enter again:")
    {
        float x = ReadfloatNumber(ErrorMessage);
    
        while (!IsNumberBetween(x, From, To))
        {
            cout << ErrorMessage;
            x = ReadfloatNumber();
        }
        return x;
    }

    static bool IsValideDate(clsDate Date) {
        return clsDate::IsValidDate(Date);
    }

    static string ReadString() {
        string str;
        getline(cin >> ws, str);
        return str;
    }

};