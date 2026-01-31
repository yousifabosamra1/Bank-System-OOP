#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "clsString.h"
#include "clsPerson.h"
#include "clsScreen.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsMainScreen.h"
#include "clsManageUsersScreen.h"
#include "Global.h"
#include "clsRegisterLoginScreen.h"
using namespace std;

class clsMainScreen : protected clsScreen
{
private:

	enum enMainMeanueOptions {
		eClientList = 1, eAddNewClient =2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5,
		eTansactions = 6, eManageUsers = 7,RegisterLogin=8, eLogout = 9
	};

	static short _ReadMainMeanueOptions()
	{
		cout << "\t\t\t\t\tChooce Options From [1 to 9] ?";
		short chooce = clsInputValidate::ReadshNumberBetween(1, 9,"\t\t\t\t\tPlease Enter Number From 1 to 8");
		return chooce;
	}

	static  void _GoBackToMainMeanue(string message="Press Any key to back to main meanue... ")
	{
		cout << message;
		system("pause>0");
		ShowMainMeanue();
	}

	static  void _GoBackToMainMeanuefromTransaction(string message = "Press Any key to back to main meanue... ")
	{
		cout << message;
		ShowMainMeanue();
	}

	static void _ShowClientListScreen()
	{
		clsClientListScreen::ShowClientList();
	}

	static void _ShowAddNewClientScreen()
	{
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}

	static void _ShowDeleteClientScreen()
	{
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}

	static void _ShowUpdateClientScreen()
	{
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _ShowFindClientScreen()
	{
		clsFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTansactionsScreen()
	{
		clsTransactionsMainScreen::ShowTransactionMeanue();
	}

	static void _ShowManageUsersScreen()
	{
		clsManageUsersScreen::ShowManageUsersScreen();
	}

	static void _ShowRegisterLoginScreen()
	{
		clsRegisterLoginScreen::ShowRegisterLoginScreen();
	}

	static void _ShowLogoutScreen()
	{
		CurrentUser = clsUser::Find("", "");
	}

	static void _PerformMainMeanueScreen(enMainMeanueOptions MainOptions)
	{
		switch (MainOptions)
		{
		case enMainMeanueOptions::eClientList:
		{
			system("cls");
			_ShowClientListScreen();
			_GoBackToMainMeanue("\n\tPress Any key to back to main meanue...");
			break;
		}
		case enMainMeanueOptions::eAddNewClient:
		{
			system("cls");
			_ShowAddNewClientScreen();
			_GoBackToMainMeanue();
			break;
		}
		case enMainMeanueOptions::eDeleteClient:
		{
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMeanue();
			break;
		}
		case enMainMeanueOptions::eUpdateClient:
		{
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMeanue();
			break;
		}
		case enMainMeanueOptions::eFindClient:
		{
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMeanue();
			break;
		}
		case enMainMeanueOptions::eTansactions:
		{
			system("cls");
			_ShowTansactionsScreen();
			_GoBackToMainMeanuefromTransaction("\n\t\t\t\t\tPress Any key to back to main meanue...");
			break;
		}
		case enMainMeanueOptions::eManageUsers:
		{
			system("cls");
			_ShowManageUsersScreen();
			_GoBackToMainMeanuefromTransaction("\n\t\t\t\t\tPress Any key to back to main meanue...");
			break;
		}
		case enMainMeanueOptions::RegisterLogin:
		{
			system("cls");
			_ShowRegisterLoginScreen();
			_GoBackToMainMeanue("\n\t\tPress Any key to back to main meanue...");
			break;
		}
		case enMainMeanueOptions::eLogout:
		{
			system("cls");
			_ShowLogoutScreen();
			break;
		}
		}
	}

public:

	static void ShowMainMeanue()
	{
		system("cls");
		_HeaderScreen("\t\t  Main Screen");

		cout << "\t\t\t\t\t==============================================\n";
		cout << "\t\t\t\t\t\t\t  Main Meanue";
		cout << "\n\t\t\t\t\t==============================================\n";
		cout << "\t\t\t\t\t  [1] Show Client List" << endl;
		cout << "\t\t\t\t\t  [2] Add New Client" << endl;
		cout << "\t\t\t\t\t  [3] Delete Client" << endl;
		cout << "\t\t\t\t\t  [4] Update Client" << endl;
		cout << "\t\t\t\t\t  [5] Fine Client" << endl;
		cout << "\t\t\t\t\t  [6] Transaction" << endl;
		cout << "\t\t\t\t\t  [7] Manage Users" << endl;
		cout << "\t\t\t\t\t  [8] Register Login" << endl;
		cout << "\t\t\t\t\t  [9] Logout" << endl;
		cout << "\t\t\t\t\t==============================================\n";
		_PerformMainMeanueScreen((enMainMeanueOptions)(_ReadMainMeanueOptions()));
	}

};

