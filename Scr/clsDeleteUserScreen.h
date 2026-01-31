#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;

class clsDeleteUserScreen :protected clsScreen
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
	static void ShowDeleteUserScreen()
	{
		clsScreen::_HeaderScreen("\t\tDelete User Screen");

		string UserName = "";
		cout << "\nPlease Enter User Name? ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExit(UserName)||UserName=="Admin")
		{
			if (UserName == "Admin")
			{
				cout << "\nSorry You cant Delete Admin please enter another one (-\n";
			}
			else
			{
				cout << "\nThe User Name Is Not found Please Try again!.. ";
			}
			
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);
		_PrintUser(User);

		char answer = 'n';
		cout << "Are You Sure you want do Delete the User .. Y/N?";
		answer = clsInputValidate::ReadChar();

		if (answer == 'Y' || answer == 'y')
		{
			if (User.Deleted())
			{
				cout << "\nDeleted is Succsesed! ..\n";
				_PrintUser(User);
			}
			else
			{
				cout << "\nError User is not Deleted )-\n";
			}
		}
	}
};

