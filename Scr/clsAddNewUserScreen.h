#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;

class clsAddNewUserScreen : protected clsScreen
{
private:
	
    static void _PrintUser(clsUser User)
    {
		cout << "\n****************************************\n";
        cout << "\n\t\tUser Card:";
		cout << "\n****************************************\n";
        cout << "\nFirstName   : " << User.FristName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
		cout << "\n****************************************\n";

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

public:
	static void ShowAddNewUserScreen()
	{
		clsScreen::_HeaderScreen("\t\tAdd New User Screen");
		string UserName = "";
		cout << "\nPlease Enter User Name? ";
		UserName = clsInputValidate::ReadString();
		while (clsUser::IsUserExit(UserName))
		{
			cout << "\nThe UserName Is Used! Please Enter another:..? ";
			UserName = clsInputValidate::ReadString();
		}
		clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

		_ReadUserInfo(NewUser);

		clsUser::enSaveResults SaveResult;
		SaveResult = NewUser.SaveModeResult();

		switch (SaveResult)
		{
		case clsUser::enSaveResults::svSuccseded:
		{
			cout << "\nThe Add Is Succsesed!..\n";
			_PrintUser(NewUser);
			break;
		}
		case clsUser::enSaveResults::svFaildEmptyObject:
		{
			cout << "\nError User is not save beacuse is empty.";
			break;
		}
		case clsUser::enSaveResults::svFaildAccountNumberExits:
		{
			cout << "\nError User was not saved because User Name is used!\n";
			break;
		}
		}
	}
};

