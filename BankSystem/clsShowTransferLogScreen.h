#pragma once

#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include <fstream>
#include "clsBankClients.h" 
#include "clsUser.h"

class ShowTransferLogScreen : protected clsScreen
{
private:

    static void PrintTransferRegisterRecordLine(clsBankClient::stTransferRegisterRecord Record)
    {
        cout << setw(8) << left << ""
            << "| " << left << setw(23) << Record.DateTime
            << "| " << left << setw(12) << Record.SourceAccount
            << "| " << left << setw(12) << Record.DestinationAccount
            << "| " << left << setw(10) << Record.Amount
            << "| " << left << setw(12) << Record.SourceBalanceAccount
            << "| " << left << setw(12) << Record.DestinationBalanceAccount
            << "| " << left << setw(10) << Record.UserName;
    }

public:
    static void ShowTransferRegisterScreen()
    {
        if (!CheckAccessRight(clsUser::enPermissions::pShowTrnsferLog))
        {
            return;
        }

        vector <clsBankClient::stTransferRegisterRecord> vTransferRegisterRecord = clsBankClient::GetTransferLogList();

        string Title = "Transfer Register List Screen";
        string SubTitle = "\t\t(" + to_string(vTransferRegisterRecord.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "_______________________________________________________________________________________________________________\n" << endl;

        cout << setw(8) << left << ""
            << "| " << left << setw(23) << "Date/Time"
            << "| " << left << setw(12) << "S.Acc"
            << "| " << left << setw(12) << "D.Acc"
            << "| " << left << setw(10) << "Amount"
            << "| " << left << setw(12) << "S.Balance"
            << "| " << left << setw(12) << "D.Balance"
            << "| " << left << setw(10) << "User";

        cout << "\n" << setw(8) << left << "" << "_______________________________________________________________________________________________________________\n" << endl;

        if (vTransferRegisterRecord.size() == 0)
            cout << "\t\t\t\tNo Transfer Records Available In the System!";
        else
        {
            for (clsBankClient::stTransferRegisterRecord Record : vTransferRegisterRecord)
            {
                PrintTransferRegisterRecordLine(Record);
                cout << endl;
            }
        }

        cout << setw(8) << left << "" << "_______________________________________________________________________________________________________________\n" << endl;
    }
};