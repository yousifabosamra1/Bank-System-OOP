#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;

class clsDeleteClientScreen : protected clsScreen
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
	static void ShowDeleteClientScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eDeleteClient))
		{
			return;
		}

		clsScreen::_HeaderScreen("\t\tDelete Client Screen");

		string AccountNumber = "";
		cout << "\nPlease Enter Account Number? ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExit(AccountNumber))
		{
			cout << "\nThe Account Number Is Not found Please Try again!.. ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		char answer = 'n';
		cout << "Are You Sure you want do Delete the Client .. Y/N?";
		answer = clsInputValidate::ReadChar();

		if (answer == 'Y' || answer == 'y')
		{
			if (Client.Deleted())
			{
				cout << "\nDeleted is Succsesed! ..\n";
				_PrintClient(Client);
			}
			else
			{
				cout << "\nError Client is not Deleted )-\n";
			}
		}
	}
};

