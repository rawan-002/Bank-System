#pragma once

#include <iostream>
#include "clsBankClients.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include <vector>

using namespace std;

class clsAddNewClientScreen: protected clsScreen
{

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

   static void _PrintClient(clsBankClient Client)
   {
       cout << "\n\n______________________________";
       cout << "\nClient Card:";
       cout << "\n______________________________";
       cout << "\nFirstName      : " << Client.FirstName;
       cout << "\nLastName       : " << Client.LastName;
       cout << "\nFull Name      : " << Client.FullName();
       cout << "\nEmail          : " << Client.Email;
       cout << "\nPhone          : " << Client.Phone;
       cout << "\nAccount Number : " << Client.AccountNumber();
       cout << "\nPinCode        : " << Client.PinCode;
       cout << "\nBalance        : " << Client.AccountBalance;
       cout << "\n______________________________\n";
   }

public:

    static void ShowAddNewClientScreen()
    {
        _DrawScreenHeader("\tAdd New Client Screen");

        string AccountNumber = "";

        cout << "\nPlease Enter Account Number : ";
        AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << " \nAccount Number is Already Used, Choose Another One : ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

        _ReadClientInfo(NewClient);


        clsBankClient::enSavedResults SaveResults;

        SaveResults = NewClient.Save();

        switch (SaveResults)
        {
        case clsBankClient::enSavedResults::svSucceeded:
        {
            cout << "\nAccount Added Seccussfully !";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClient::enSavedResults::svFaildEmptyObject:
        {
            cout << "\nError ! Account Was Not Saved Because It's Empty ";
            break;
        }
        case clsBankClient::enSavedResults::svFaildAccountNumberExits:
        {
            cout << "\nError ! Account is Already Exits, Try Another Account Number";
            break;
        }
        }
    }

    };

