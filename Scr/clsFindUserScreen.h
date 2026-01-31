#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;

class clsFindUserScreen : protected clsScreen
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

public:
	static void ShowFindUserScreen()
	{
		clsScreen::_HeaderScreen("Find User Screen");
		cout << "\nPlease Enter UserName? ";
		string username = clsInputValidate::ReadString();

		while (!clsUser::IsUserExit(username))
		{
			cout << "\nThe User Is Used! Please Enter another:..? ";
			username = clsInputValidate::ReadString();
		}
		clsUser User = clsUser::Find(username);
		if (!User.IsEmpty())
		{
			cout << "\nUser Found :-)\n";
		}
		else
		{
			cout << "\nUser Was not Found :-(\n";
		}

		_PrintUser(User);
	}
};

