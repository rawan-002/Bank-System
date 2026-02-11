
#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClients.h"
#include "clsInputValidate.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
{
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\n\n___________________";
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPinCode     : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }

    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "\nEnter First Name :";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter Last Name :";
        Client.LastName = clsInputValidate::ReadString();

        cout << "\nEnter Email :";
        Client.Email = clsInputValidate::ReadString();

        cout << "\nEnter Phone :";
        Client.Phone = clsInputValidate::ReadString();

        cout << "\nEnter Pin Code :";
        Client.PinCode = clsInputValidate::ReadString();

        cout << "\nEnter Account Balance :";
        Client.AccountBalance = clsInputValidate::ReadNumber<float>();
    }

public:

    static void ShowUpdateClientScreen()
    {

        _DrawScreenHeader("\tUpdate Client Screen");

        string AccountNumber = "";

        cout << "Please Enter Client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "Account Number is Not Found, Please Enter Another One :";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);
        cout << "\n\nUpdate Client Info:";
        cout << "\n_______________________\n";

        _ReadClientInfo(Client1);

        clsBankClient::enSavedResults SaveResults;

        SaveResults = Client1.Save();

        switch (SaveResults)
        {
        case clsBankClient::enSavedResults::svSucceeded:
        {
            cout << "\nAccount Updated Seccussfully !";
            _PrintClient(Client1);
            break;
        }
        case clsBankClient::enSavedResults::svFaildEmptyObject:
        {
            cout << "\nError ! Account Was Not Saved Because It's Empty ";
            break;
        }
        }
    }
};

