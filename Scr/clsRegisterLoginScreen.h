#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include <iomanip>
#include <vector>
#include "clsString.h"
class clsRegisterLoginScreen : protected clsScreen
{
private:
	static void _PrintList(clsUser::stRegisterLogin Login)
	{
		cout << "\t\t| " << left << setw(40) << Login.DataTime;
		cout << "| " << left << setw(15) << Login.UserName ;
		cout << "| " << left << setw(15) << Login.Password;
		cout << "| " << left << setw(10) << Login.Premissions;
	}

public:
	static void ShowRegisterLoginScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eRegisterLogin))
		{
			return;
		}

		vector< clsUser::stRegisterLogin> vLogin = clsUser::GetRegisterFromFile();
		string title = "\tRegister Login List(";
		string head = to_string(vLogin.size()) + ") Users (s)";
		clsScreen::_HeaderScreen(title, head);

		cout << "\n\t\t___________________________________________________________________________________________\n\n";
		cout << "\t\t| " << left << setw(40) << "Date/Time";
		cout << "| " << left << setw(15) << "UserName";
		cout << "| " << left << setw(15) << "Password";
		cout << "| " << left << setw(10) << "Premissions";
		cout << "\n\t\t___________________________________________________________________________________________\n";
		if (vLogin.size() == 0)
		{
			cout << "\t\t\t\tNo Logins Available In the System!";
		}
		else

			for (clsUser::stRegisterLogin Login : vLogin)
			{
				_PrintList(Login);
				cout << endl;
			}
		
		cout << "\n\t\t___________________________________________________________________________________________\n";
	}
};

