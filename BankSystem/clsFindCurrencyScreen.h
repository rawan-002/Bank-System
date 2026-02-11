#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsCurrency.h"

using namespace std;

class clsFindCurrencyScreen:protected clsScreen
{

    static void _PrintCurrencyCard(clsCurrency Currency)
    {
        cout << "\n\n___________________";
        cout << "\Curency Code Card:";
        cout << "\n___________________";
        cout << "\nCountry          : " << Currency.CurrencyCode();
        cout << "\nCurrency Code    : " << Currency.CurrencyCode();
        cout << "\nCurrency Name    : " << Currency.CurrencyName();
        cout << "\nRate             : " << Currency.Rate();
        cout << "\n___________________\n";
    }

    static void _ShowResults(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\n Currency Found !";
            _PrintCurrencyCard(Currency);
        }
        else
        {
            cout << "\nCurrency Was NOT Found !";
        }
    }

public:


    static void ShowFindCurrencyScreen()
    {
        _DrawScreenHeader("\tFind Currency Screen");

        cout << "\nFind By :[1] Code  or [2] Country ? : ";

        short Answer = 1;
        cin >> Answer;


        if (Answer == 1)
        {
            string CurrencyCode;
            cout << "\nPlease Enter Currency Code : ";
            CurrencyCode = clsInputValidate::ReadString();
            clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
            _ShowResults(Currency);
        }
        if (Answer == 2)
        {
            string Country;
            cout << "\nPlease Enter Currency Country : ";
            Country = clsInputValidate::ReadString();
            clsCurrency Currency = clsCurrency::FindByCountry(Country);
            _ShowResults(Currency);
        }
    }
};

