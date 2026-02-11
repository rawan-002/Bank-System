#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsCurrency.h"

using namespace std;

class clsShowCurrenciesListScreen : protected clsScreen
{
private:
    static void PrintCurrenciesRecordLine(clsCurrency::stCurrencyrRecord Record)
    {
        cout << setw(8) << left << ""
            << "| " << left << setw(30) << Record.Country     
            << "| " << left << setw(10) << Record.CurrencyCode
            << "| " << left << setw(30) << Record.CurrencyName
            << "| " << left << setw(10) << fixed << setprecision(3) << Record.Rate;
    }

public:
    static void ShowCurrencyExchangeScreen()
    {
        vector <clsCurrency::stCurrencyrRecord> vCurrencyExchangeRecord = clsCurrency::GetCurrencyList();

        string Title = "Currency Exchange List Screen";
        string SubTitle = "(" + to_string(vCurrencyExchangeRecord.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << endl << setw(8) << left << ""
            << "______________________________________________________________________________________________________\n" << endl;

        cout << setw(8) << left << ""
            << "| " << left << setw(30) << "Country Name"
            << "| " << left << setw(10) << "Code"
            << "| " << left << setw(30) << "Currency Name"
            << "| " << left << setw(10) << "Rate";

        cout << endl << setw(8) << left << ""
            << "______________________________________________________________________________________________________\n" << endl;

        if (vCurrencyExchangeRecord.size() == 0)
        {
            cout << "\t\t\t\tNo Currency Records Available In the System!";
        }
        else
        {
            for (const clsCurrency::stCurrencyrRecord& Record : vCurrencyExchangeRecord)
            {
                if (Record.CurrencyCode != "")
                {
                    PrintCurrenciesRecordLine(Record);
                    cout << endl;
                }
            }
        }

        cout << setw(8) << left << ""
            << "______________________________________________________________________________________________________\n" << endl;
    }
};