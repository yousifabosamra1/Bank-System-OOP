#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;

class clsAddNewClientScreen :protected clsScreen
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
	static void ShowAddNewClientScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eAddNewClient))
		{
			return;
		}


		clsScreen::_HeaderScreen("\t\tAdd New Client Screen");
		string AccountNumber = "";
		cout << "\nPlease Enter Account Number? ";
		AccountNumber = clsInputValidate::ReadString();
		while (clsBankClient::IsClientExit(AccountNumber))
		{
			cout << "\nThe Account Is Used! Please Enter another:..? ";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Newclient = clsBankClient::GetAddNewclientObject(AccountNumber);

		_ReadClientInfo(Newclient);

		clsBankClient::enSaveResults SaveResult;
		SaveResult = Newclient.SaveModeResult();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResults::svSuccseded:
		{
			cout << "\nThe Add Is Succsesed!..\n";
			_PrintClient(Newclient);
			break;
		}
		case clsBankClient::enSaveResults::svFaildEmptyObject:
		{
			cout << "\nError Account is not save beacuse is empty.";
			break;
		}
		case clsBankClient::enSaveResults::svFaildAccountNumberExits:
		{
			cout << "\nError account was not saved because account number is used!\n";
			break;
		}
		}
	}
};

