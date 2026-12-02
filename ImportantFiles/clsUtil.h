#pragma once
#include <iostream>
#include <string>
#include <cstdlib>   // rand, srand
#include <ctime> 
#include "clsDate.h"

using namespace std;

class clsUtil
{
public:

    static const short EncryptionKey = 2;
    enum enPrime { Prime = 1, NotPrime = 2 };
    enum enCharType { SmallLetter = 1, CapitalLetter = 2, Digit = 3, MixChars = 4, SpecialCharacter = 5 };

    // ---------- Multiplication table ----------
    static void PrintTableHeader()
    {
        cout << "\t";
        for (int i = 1; i <= 10; i++)
            cout << i << "\t";
        cout << "\n-------------------------------------------------------------------------------\n";
    }

    static string ColumnSeparator(int i)
    {
        return (i < 10) ? "     |" : "    |";
    }

    static void PrintMultiplicationTable()
    {
        PrintTableHeader();
        for (int i = 1; i <= 10; i++)
        {
            cout << i << ColumnSeparator(i) << "\t";
            for (int j = 1; j <= 10; j++)
                cout << i * j << "\t";
            cout << endl;
        }
    }

    // ---------- Prime numbers ----------
    static enPrime CheckPrime(int n)
    {
        if (n < 2)
            return enPrime::NotPrime;
        int m = n / 2;
        for (int i = 2; i <= m; i++)
        {
            if (n % i == 0)
                return enPrime::NotPrime;
        }
        return enPrime::Prime;
    }

    static void PrintPrimeNumbersFrom1To(int n)
    {
        cout << "prime numbers from 1 to " << n << endl;
        cout << "are :" << endl;
        for (int i = 1; i <= n; i++)
        {
            if (CheckPrime(i) == enPrime::Prime)
                cout << i << endl;
        }
    }

    // ---------- Perfect numbers ----------
    static bool IsPerfectNumber(int n)
    {
        if (n <= 0)
            return false;
        int sum = 0;
        for (int i = 1; i < n; i++)
        {
            if (n % i == 0)
                sum += i;
        }
        return n == sum;
    }

    static void PrintPerfectNumberResult(int n)
    {
        if (IsPerfectNumber(n))
            cout << n << " is a perfect number " << endl;
        else
            cout << n << " is not a perfect number " << endl;
    }

    static void PrintPerfectNumbersFrom1To(int n)
    {
        for (int i = 1; i <= n; i++)
        {
            if (IsPerfectNumber(i))
                cout << i << endl;
        }
    }

    // ---------- Digits ----------
    static void PrintDigitsReversed(int number)
    {
        while (number > 0)
        {
            cout << number % 10 << endl;
            number /= 10;
        }
    }

    static int SumOfDigits(int number)
    {
        int sum = 0;
        while (number > 0)
        {
            sum += number % 10;
            number /= 10;
        }
        return sum;
    }

    static string Tabs(short NumberOfTabs)
    {
        string t = "";
        for (int i = 0; i < NumberOfTabs; i++)
            t += "\t";
        return t;
    }

    // =====================================================
    //                      Random
    // =====================================================

    static void Srand()
    {
        srand((unsigned)time(NULL));
    }

    static int RandomNumber(int From, int To)
    {
        return rand() % (To - From + 1) + From;
    }

    static char GetRandomCharacter(enCharType CharType)
    {
        if (CharType == enCharType::MixChars)
            CharType = (enCharType)RandomNumber(1, 3);

        switch (CharType)
        {
        case enCharType::SmallLetter:
            return char(RandomNumber(97, 122));
        case enCharType::CapitalLetter:
            return char(RandomNumber(65, 90));
        case enCharType::SpecialCharacter:
            return char(RandomNumber(33, 47));
        case enCharType::Digit:
            return char(RandomNumber(48, 57));
        default:
            return char(RandomNumber(65, 90));
        }
    }

    static string GenerateWord(enCharType CharType, short Length)
    {
        string Word = "";
        for (int i = 1; i <= Length; i++)
            Word += GetRandomCharacter(CharType);
        return Word;
    }

    static string GenerateKey(enCharType CharType = enCharType::CapitalLetter)
    {
        string Key = "";
        Key = GenerateWord(CharType, 4) + "-";
        Key += GenerateWord(CharType, 4) + "-";
        Key += GenerateWord(CharType, 4) + "-";
        Key += GenerateWord(CharType, 4);
        return Key;
    }

    static void GenerateKeys(short NumberOfKeys, enCharType CharType = enCharType::CapitalLetter)
    {
        for (int i = 1; i <= NumberOfKeys; i++)
            cout << "Key [" << i << "] : " << GenerateKey(CharType) << endl;
    }

    static string EncryptText(string text, short encribtionkey = EncryptionKey) {
        for (int i = 0; i < text.length(); i++)
        {
            text[i] = char((int)text[i] + encribtionkey);
        }
        return text;
    }

    static string DecryptText(string text, short encribtionkey = EncryptionKey) {
        for (int i = 0; i < text.length(); i++)
        {
            text[i] = char((int)text[i] - encribtionkey);
        }
        return text;
    }

    static void FillArrayWithRandomNumbers(int arr[], int arrLength, int From, int To)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = RandomNumber(From, To);
    }

    static void FillArrayWithRandomWords(string arr[], int arrLength, enCharType CharType, short Wordlength)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = GenerateWord(CharType, Wordlength);
    }

    static void FillArrayWithRandomKeys(string arr[], int arrLength, enCharType CharType = enCharType::CapitalLetter)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = GenerateKey(CharType);
    }

    static void Swap(int &A, int &B)
    {
        int Temp = A;
        A = B;
        B = Temp;
    }

    static void Swap(string &A, string &B)
    {
        string Temp = A;
        A = B;
        B = Temp;
    }

    static void Swap(double &A, double &B)
    {
        double Temp = A;
        A = B;
        B = Temp;
    }

    static void Swap(char &A, char &B)
    {
        char Temp = A;
        A = B;
        B = Temp;
    }

    static void Swap(bool &A, bool &B)
    {
        bool Temp = A;
        A = B;
        B = Temp;
    }

    static void Swap(clsDate &A, clsDate &B)
    {
        clsDate Temp = A;
        A = B;
        B = Temp;
    }

    static void ShuffleArray(int arr[], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
            Swap(arr[RandomNumber(0, arrLength - 1)], arr[RandomNumber(0, arrLength - 1)]);
    }

    static void ShuffleArray(string arr[], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
            Swap(arr[RandomNumber(0, arrLength - 1)], arr[RandomNumber(0, arrLength - 1)]);
    }

    // =====================================================
    //                  Convert Number TO Text
    // =====================================================

    static string NumberToText(int number)
    {
        if (number == 0)
        {
            return "";
        }
    
        if (number >= 1 && number <= 19)
        {
            string arr[] = { "", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
                "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen", "seventeen",
                "eighteen", "nineteen" };
    
            return arr[number] + " ";
        }
    
        if (number >= 20 && number <= 99)
        {
            string arr[] = { "", "", "twenty", "thirty", "forty", "fifty", "sixty", "seventy", "eighty", "ninety" };
    
            return arr[number / 10] + " " + NumberToText(number % 10);
        }
    
        if (number >= 100 && number <= 199)
        {
            return "one hundred " + NumberToText(number % 100);
        }
    
        if (number >= 200 && number <= 999)
        {
            return NumberToText(number / 100) + "hundred " + NumberToText(number % 100);
        }
    
        if (number >= 1000 && number <= 1999)
        {
            return "one thousand " + NumberToText(number % 1000);
        }
    
        if (number >= 2000 && number <= 999999)
        {
            return NumberToText(number / 1000) + "thousand " + NumberToText(number % 1000);
        }
    
        if (number >= 1000000 && number <= 1999999)
        {
            return "one million " + NumberToText(number % 1000000);
        }
    
        if (number >= 2000000 && number <= 999999999)
        {
            return NumberToText(number / 1000000) + "million " + NumberToText(number % 1000000);
        }
    
        if (number >= 1000000000 && number <= 1999999999)
        {
            return "one billion " + NumberToText(number % 1000000000);
        }
    
        else
        {
            return NumberToText(number / 1000000000) + "billions " + NumberToText(number % 1000000000);
        }
    }
};
 