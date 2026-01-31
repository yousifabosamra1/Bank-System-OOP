#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "clsString.h"
#include "clsPerson.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsMainScreen.h"
#include "clsUtil.h"
using namespace std;

class clsDepositScreen :protected clsScreen
{
private:
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\n****************************************\n";
		cout << "\t\tClient Card";
		cout << "\n****************************************\n";
		cout << "FristName : " << Client.FristName;
		cout << "\nLastName : " << Client.LastName;
		cout << "\nFullName : " << Client.FullName();
		cout << "\nEmail : " << Client.Email;
		cout << "\nPhone : " << Client.Phone;
		cout << "\nAcc Number : " << Client.AccountNumber();
		cout << "\nPinCode : " << Client.PinCode;
		cout << "\nAccount Balance : " << Client.Balance;
		cout << "\n****************************************\n";

	}

public:
	static void ShowDepositScreen()
	{
		clsScreen::_HeaderScreen("\tDeposit Screen");

		cout << "Please Enter the Account Number ? ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExit(AccountNumber))
		{
			cout << "\nThe Account Client[" << AccountNumber << "] Is Not Found ";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		cout << "\n\nEnter Money to you want to Deposit it in your Account: ";
		double balance = 0;
		balance = clsInputValidate::ReadDblNumber();

		cout << "\nAre you sure you want to perform this transaction? Y/n ";
		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			Client.Deposit(balance);
			cout << "\nAmount Deposited Successfully.\n";
			cout << "\nNew Balance Is: " << Client.Balance<<endl;

		}
		else
		{
			cout << "\nOperation was cancelled.\n";
		}
	}

};

