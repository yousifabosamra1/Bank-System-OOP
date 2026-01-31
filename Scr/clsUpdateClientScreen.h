#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;

class clsUpdateClientScreen:protected clsScreen
{
private:
	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "\nEnter FristName? ";
		Client.FristName = clsInputValidate::ReadString();

		cout << "\nEnter LastName? ";
		Client.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email? ";
		Client.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone? ";
		Client.Phone = clsInputValidate::ReadString();

		cout << "\nEnter PinCode? ";
		Client.PinCode = clsInputValidate::ReadString();

		cout << "\nEnter Balance? ";
		Client.Balance = clsInputValidate::ReadDblNumber();
	}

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
	static void ShowUpdateClientScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eUpdateClients))
		{
			return;
		}

		
		clsScreen::_HeaderScreen("\t\tUpdate Client Screen");

		string Accountnumber = "";
		cout << "\nPlease Enter Account Number? ";
		Accountnumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExit(Accountnumber))
		{
			cout << "\nAccount Number is not Found...Enter Another Acc?";
			Accountnumber = clsInputValidate::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(Accountnumber);
		_PrintClient(Client1);

		cout << "\n\nUptade Client info: \n";
		cout << "_____________________________________\n";

		_ReadClientInfo(Client1);

		clsBankClient::enSaveResults SaveResult;

		SaveResult = Client1.SaveModeResult();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResults::svSuccseded:
		{
			cout << "\nAccount Update succsesfuly:.\n";
			_PrintClient(Client1);
			break;
		}
		case clsBankClient::enSaveResults::svFaildEmptyObject:
		{
			cout << "\n\Error Account Was not found because its Empty";
			break;
		}
		}
	}
};

