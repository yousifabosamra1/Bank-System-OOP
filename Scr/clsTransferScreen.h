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
#include "clsBankClient.h"
using namespace std;
class clsTransferScreen :protected clsScreen
{
private:
	static void _PrintCard(clsBankClient Client)
	{
		cout << "\n=========================\n";
		cout << "Client Card";
		cout << "\n=========================\n\n";
		cout << "Full Name: " << Client.FullName();
		cout << "\nAcc Number: " << Client.AccountNumber();
		cout << "\nBalance: " << Client.Balance;
		cout << "\n=========================\n\n";
	}

public:
	static void ShowTransferScreen()
	{
		cout << "\nPlease Enter AccountNumber To Transfer From  : ";
		string AccountNumber1 = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExit(AccountNumber1))
		{
			cout << "\nThe Account Is Used! Please Enter another:..? ";
			AccountNumber1 = clsInputValidate::ReadString();
		}
		clsBankClient Client1 = clsBankClient::Find(AccountNumber1);
		_PrintCard(Client1);


		cout << "\nPlease Enter AccountNumber from Transfer To  : ";
		string AccountNumber2 = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExit(AccountNumber2))
		{
			cout << "\nThe Account Is Used! Please Enter another:..? ";
			AccountNumber2 = clsInputValidate::ReadString();
		}
		clsBankClient Client2 = clsBankClient::Find(AccountNumber2);
		_PrintCard(Client2);

		double amount = 0;
		cout << "\nEnter Amount ? ";
		cin >> amount;
		while (amount > Client1.Balance)
		{
			cout << "\nAmount Not Completed in your Account Please Enter A less Balance: ";
			cin >> amount;
		} 

		char answer = 'n';
		cout << "\nAre You Sure To Do The Transfer This ? Y/n ";
		cin >> answer;

		if (answer == 'Y' || answer == 'y')
		{
			Client1.Withdraw(amount);
			Client2.Deposit(amount);

			cout << "\nTransfer Done Succsesfuly!\n\n";

			clsBankClient::RigesterTransfer(amount, Client1, Client2,CurrentUser.UserName);

			_PrintCard(Client1);
			_PrintCard(Client2);
		} 
		

	}
};

