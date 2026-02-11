#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include "clsUser.h"
#include <fstream>

using namespace std;

class clsBankClient : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDelete = false;


    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::Split(Line, Seperator);

        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

    }

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += Client.FirstName + Seperator;
        stClientRecord += Client.LastName + Seperator;
        stClientRecord += Client.Email + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += Client.PinCode + Seperator;
        stClientRecord += to_string(Client.AccountBalance);

        return stClientRecord;

    }

    static  vector <clsBankClient> _LoadClientsDataFromFile()
    {

        vector <clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

                clsBankClient Client = _ConvertLinetoClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();

        }

        return vClients;

    }

    static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out); // وضع الكتابة (مسح المحتوى القديم)

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsBankClient C : vClients)
            {
                if (C._MarkedForDelete == false)
                {
                    DataLine = _ConverClientObjectToLine(C);
                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }
    }

    void _Update()
    {
        vector <clsBankClient> _vClients;

        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }
        }
        _SaveCleintsDataToFile(_vClients);
    }


    void _AddDataLineToFile(string Line) {

        fstream MyFile;

        MyFile.open("Clients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << Line << endl;

            MyFile.close();

        }

    }
    void _AddNew()
    {
        _AddDataLineToFile(_ConverClientObjectToLine(*this));
    }

public:

    struct stTransferRegisterRecord
    {
        string DateTime;
        string SourceAccount;
        string DestinationAccount;
        string Amount;
        string SourceBalanceAccount;
        string DestinationBalanceAccount;
        string UserName;
    };


    clsBankClient(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string AccountNumber, string PinCode,
        float AccountBalance) :
        clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }


    string AccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

   /* void Print()
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName      : " << FirstName;
        cout << "\nLastName       : " << LastName;
        cout << "\nFull Name      : " << FullName();
        cout << "\nEmail          : " << Email;
        cout << "\nPhone          : " << Phone;
        cout << "\nAccount Number : " << _AccountNumber;
        cout << "\nPinCode        : " << _PinCode;
        cout << "\nBalance        : " << _AccountBalance;
        cout << "\n___________________\n";

    }*/



    static clsBankClient Find(string AccountNumber, string PinCode)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }
    static clsBankClient Find(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }

    enum enSavedResults { svFaildEmptyObject = 0, svSucceeded = 1,svFaildAccountNumberExits = 2 };
    enSavedResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            return enSavedResults::svFaildEmptyObject;
        }

        case enMode::UpdateMode:
        {

            _Update();

            return enSavedResults::svSucceeded;
            break;
        }
        case enMode::AddNewMode:
        {
            if (clsBankClient::IsClientExist(_AccountNumber))
            {
                return enSavedResults::svFaildAccountNumberExits;
            }
            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSavedResults::svSucceeded;

            }
            break;
        }
        }
    }

    static bool IsClientExist(string AccountNumber)
    {

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        return (!Client1.IsEmpty());
    }

    bool Delete()
    {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == _AccountNumber)
            {
                C._MarkedForDelete = true;
                break;
            }

        }

        _SaveCleintsDataToFile(_vClients);

        *this = _GetEmptyClientObject();

        return true;

    }


    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
	 return clsBankClient(enMode::AddNewMode,"","","","", AccountNumber,"",0);    }

    static vector <clsBankClient> GetClientList()
    {
        return _LoadClientsDataFromFile();
    }

    static float GetTotalBalances()
    {
        vector <clsBankClient> vClients = clsBankClient::GetClientList();

        double TotalBalances = 0;

        for (clsBankClient Client : vClients)
        {

            TotalBalances += Client.AccountBalance;
        }

        return TotalBalances;

    }

    void Deposit(double Amount)
    {
        _AccountBalance += Amount;
        Save();
    }

    bool Withdraw(double Amount)
    {
        if (Amount > _AccountBalance)
        {
            return false;
        }
        else
        {
            _AccountBalance -= Amount;
            Save();
            return true;
        }

    }
    
    struct stTransferRegisterRecord;

    static stTransferRegisterRecord _ConvertTransferRegisterLineToRecord(string Line, string Seperator = "#//#")
    {
        stTransferRegisterRecord Record;
        vector<string> vData = clsString::Split(Line, Seperator);

        if (vData.size() >= 7)
        {
            Record.DateTime = vData[0];
            Record.SourceAccount = vData[1];
            Record.DestinationAccount = vData[2];
            Record.Amount = vData[3];
            Record.SourceBalanceAccount = vData[4];
            Record.DestinationBalanceAccount = vData[5];
            Record.UserName = vData[6];
        }
        return Record;
    }

    string _PrepareTransferLogRecord(float Amount, clsBankClient& DestinationClient, string UserName, string Seperator = "#//#")
    {
        string TransferRecord = "";
        TransferRecord += clsDate::GetSystemDateTimeString() + Seperator;
        TransferRecord += AccountNumber() + Seperator;               // الحساب المصدر
        TransferRecord += DestinationClient.AccountNumber() + Seperator; // الحساب الهدف
        TransferRecord += to_string(Amount) + Seperator;             // المبلغ
        TransferRecord += to_string(AccountBalance) + Seperator;     // رصيد المصدر
        TransferRecord += to_string(DestinationClient.AccountBalance) + Seperator; // رصيد الهدف
        TransferRecord += UserName;                                  // اسم المستخدم
        return TransferRecord;
    }

    void RegisterTransferLog(float Amount,
        clsBankClient& DestinationClient,
        string UserName)
    {
        string stDataLine =
            _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }


    bool Transfer(float Amount, clsBankClient& DestinationClinet, string UserName )
    {
        if (Amount > AccountBalance)
        {
            return false;
        }
        Withdraw(Amount);
        DestinationClinet.Deposit(Amount);
        RegisterTransferLog(Amount, DestinationClinet, UserName);
        return true;
    }



    static  vector <stTransferRegisterRecord> GetTransferLogList()
    {
        vector <stTransferRegisterRecord> vTransferRegisterRecord;

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;

            stTransferRegisterRecord TransferRegisterRecord;

            while (getline(MyFile, Line))
            {

                TransferRegisterRecord = _ConvertTransferRegisterLineToRecord(Line);

                vTransferRegisterRecord.push_back(TransferRegisterRecord);

            }

            MyFile.close();

        }

        return vTransferRegisterRecord;

    }

};