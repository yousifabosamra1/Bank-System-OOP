#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;

class clsUsersListScreen :protected clsScreen
{
private:
	static void PrintUsersInList(clsUser User)
	{
		cout << "\t| " << left << setw(15) << User.UserName;
		cout << "| " << left << setw(23) << User.FullName();
		cout << "| " << left << setw(15) << User.Phone;
		cout << "| " << left << setw(18) << User.Email;
		cout << "| " << left << setw(10) << User.Password;
		cout << "| " << left << setw(10) << User.Permissions;
	}

public:
	static void ShowUserList()
	{
		vector<clsUser>vUser = clsUser::GetUsersList();
		string title = "\tUsers List(";
		string head = to_string(vUser.size()) + ") User (s)";
		clsScreen::_HeaderScreen(title, head);
	
		cout << "\n\t________________________________________________________________________";
		cout << "_________________________________\n\n";
		cout << "\t| " << left << setw(15) << "User Name";
		cout << "| " << left << setw(23) << "Full Name";
		cout << "| " << left << setw(15) << "Phone";
		cout << "| " << left << setw(18) << "Email";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(10) << "Permissions";
		cout << "\n\t________________________________________________________________________";
		cout << "_________________________________\n";

		if (vUser.size() == 0)
		{
			cout << "\n\n\n\t\t\t\t\tThe List Users Is Empty)-\n\n";

		}
		else
		{
			for (clsUser u : vUser)
			{
				PrintUsersInList(u);
				cout << endl;
			}
		}
		cout << "\n\t________________________________________________________________________";
		cout << "_________________________________\n";
	}
};

