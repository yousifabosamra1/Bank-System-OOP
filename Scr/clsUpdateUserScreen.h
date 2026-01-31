#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;

class clsUpdateUserScreen:protected clsScreen
{
private:
	static void _ReadUserInfo(clsUser& User)
	{
		cout << "\nEnter FirstName: ";
		User.FristName = clsInputValidate::ReadString();

		cout << "\nEnter LastName: ";
		User.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email: ";
		User.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone: ";
		User.Phone = clsInputValidate::ReadString();

		cout << "\nEnter Password: ";
		User.Password = clsInputValidate::ReadString();

		cout << "\nEnter Permission: ";
		User.Permissions = _ReadPermissionsToSet();
	}

	static void _PrintUser(clsUser User)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FristName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nUser Name   : " << User.UserName;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermissions : " << User.Permissions;
		cout << "\n___________________\n";

	}

	static int _ReadPermissionsToSet()
	{
		int Permissions = 0;
		char answer = 'n';
		cout << "\nDo You want to give this User A Full Accses? Y/n ";
		cin >> answer;
		if (answer == 'Y' || answer == 'y')
		{
			return -1;
		}

		cout << "\nDo you want to give access to : \n ";

		cout << "\nShow Client List? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eListClients;
		}

		cout << "\nShow Add New Client? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eAddNewClient;
		}

		cout << "\nShow Delete Client? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eDeleteClient;
		}

		cout << "\nShow Update Client? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eUpdateClients;
		}

		cout << "\nShow Find Client? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eFindClient;
		}

		cout << "\nShow Transactions? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eTranactions;
		}

		cout << "\nShow Manage Users? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eManageUsers;
		}

		cout << "\nShow Register Login List? Y/n ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			Permissions += clsUser::enPermissions::eRegisterLogin;
		}
		return Permissions;
	}

public:
	static void ShowUpdateUserScreen()
	{
		clsScreen::_HeaderScreen("\t\tUpdate User Screen");

		string username = "";
		cout << "\nPlease Enter User Name? ";
		username = clsInputValidate::ReadString();

		while (!clsUser::IsUserExit(username))
		{
			cout << "\nUser Name is not Found...Enter Another Acc?";
			username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(username);
		_PrintUser(User);

		cout << "\n\nUptade User info: \n";
		cout << "_____________________________________\n";

		_ReadUserInfo(User);

		clsUser::enSaveResults SaveResult;

		SaveResult = User.SaveModeResult();

		switch (SaveResult)
		{
		case clsUser::enSaveResults::svSuccseded:
		{
			cout << "\nUser Update succsesfuly:.\n";
			_PrintUser(User);
			break;
		}
		case clsUser::enSaveResults::svFaildEmptyObject:
		{
			cout << "\n\Error User Was not found because its Empty";
			break;
		}
		}
	}
};

