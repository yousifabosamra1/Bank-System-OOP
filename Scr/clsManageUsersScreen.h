#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "clsUsersListScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
#include "clsUser.h"
using namespace std;

class clsManageUsersScreen :clsScreen
{
private:
	enum enManageUsersScreen{eListUsers=1,eAddNewUser=2,eDeleteUser=3,eUpdateUser=4,eFindUser=5,eBackToMainMenue=6};

	static short _ReadManageUserOptions()
	{
		short chooce = 0;
		cout << "\t\t\t\t\tChooce from [1 to 6]? ";
		chooce = clsInputValidate::ReadshNumberBetween(1, 6, "\nEnter Number Between 1 to 6 ...");
		return chooce;
	}

	static  void _GoBackToManageUsersMeanue(string message = "Press Any key to back to Manage Users meanue...")
	{
		cout << message;
		system("pause>0");
		ShowManageUsersScreen();
	}

	static void _ShowListUsersScreen()
	{
		clsUsersListScreen::ShowUserList();
	}

	static void _ShowAddNewUserScreen()
	{
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowDeleteUserScreen()
	{
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}

	static void _ShowUpdateUserScreen()
	{
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _ShowFindUserScreen()
	{
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _PerformManageOptions(enManageUsersScreen Manage)
	{
		switch (Manage)
		{
		case enManageUsersScreen::eListUsers:
		{
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMeanue("\n\tPress Any key to back to Manage Users meanue...");
			break;
		}
		case enManageUsersScreen::eAddNewUser:
		{
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMeanue();
			break;
		}
		case enManageUsersScreen::eDeleteUser:
		{
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMeanue();
			break;
		}
		case enManageUsersScreen::eUpdateUser:
		{
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMeanue();
			break;
		}
		case enManageUsersScreen::eFindUser:
		{
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMeanue();
			break;
		}
		case enManageUsersScreen::eBackToMainMenue:
		{

		}
		}
	}

public:
	static void ShowManageUsersScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eManageUsers))
		{
			return;
		}

		system("cls");
		_HeaderScreen("\t\tManage Users Menue Screen");
		cout << "\t\t\t\t\t==============================================\n";
		cout << "\t\t\t\t\t\t\t  Manage Meanue";
		cout << "\n\t\t\t\t\t==============================================\n";
		cout << "\t\t\t\t\t  [1] List Users" << endl;
		cout << "\t\t\t\t\t  [2] Add New User" << endl;
		cout << "\t\t\t\t\t  [3] Delete User" << endl;
		cout << "\t\t\t\t\t  [4] Update User" << endl;
		cout << "\t\t\t\t\t  [5] Fine User" << endl;
		cout << "\t\t\t\t\t  [6] Main Menue" << endl;
		cout << "\t\t\t\t\t==============================================\n";
		_PerformManageOptions((enManageUsersScreen)_ReadManageUserOptions());
	}
};

