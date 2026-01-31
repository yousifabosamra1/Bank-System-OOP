#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "clsString.h"
#include "clsPerson.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsMainScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLoginRegisters.h"
using namespace std;

class clsTransactionsMainScreen :protected clsScreen
{
private:
	enum enTransactionOptions{eDepositScreen=1,eWithdrawScreen=2,eTotalBalancesScreen=3,
		eTransferScreen=4 ,eTransferLoginRegScreen=5,eBackToMainMeanueScreen=6};

	static short _ReadTransactionsOptions()
	{
		short chooce = 0;
		cout << "\t\t\t\t\tChooce from [1 to 6]? ";
		chooce = clsInputValidate::ReadshNumberBetween(1, 6, "\nEnter Number Between 1 to 6 ...");
		return chooce;
	}

	static  void _GoBackToTransactionMeanue(string message= "Press Any key to back to Transaction meanue...")
	{
		cout << message;
		system("pause>0");
		ShowTransactionMeanue();
	}

	static void _ShowDepositScreen()
	{
		clsDepositScreen::ShowDepositScreen();
	}

	static void _ShowWithdrawScreen()
	{
		clsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalancesScreen()
	{
		clsTotalBalancesScreen::TotalBalances();
	}

	static void _ShowTransferScreen()
	{
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLoginScreen()
	{
		clsTransferLoginRegisters::ShowTransferLoginScreen();
	}

	static void _PerformTransactionsOptions(enTransactionOptions TransAction)
	{
		switch (TransAction)
		{
		case enTransactionOptions::eDepositScreen:
		{
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionMeanue();
			break;
		}
		case enTransactionOptions::eWithdrawScreen:
		{
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMeanue();
			break;
		}
		case enTransactionOptions::eTotalBalancesScreen:
		{
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionMeanue("\n\tPress Any key to back to Transaction meanue...");
			break;
		}
		case enTransactionOptions::eTransferScreen:
		{
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMeanue("\nPress Any key to back to Transaction meanue...");
			break;
		}
		case enTransactionOptions::eTransferLoginRegScreen:
		{
			system("cls");
			_ShowTransferLoginScreen();
			_GoBackToTransactionMeanue("\n\tPress Any key to back to Transaction meanue...");
			break;
		}
		case enTransactionOptions::eBackToMainMeanueScreen:
		{
			
		}
		}
	}


public:
	static void ShowTransactionMeanue()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eTranactions))
		{
			return; 
		}

		system("cls");
		_HeaderScreen("\t  Transactions Menue Screen");

		cout << "\t\t\t\t\t==============================================\n";
		cout << "\t\t\t\t\t\t  Transaction Meanue";
		cout << "\n\t\t\t\t\t==============================================\n";
		cout << "\t\t\t\t\t  [1] Deposit " << endl;
		cout << "\t\t\t\t\t  [2] Withdraw " << endl;
		cout << "\t\t\t\t\t  [3] Total Balances " << endl;
		cout << "\t\t\t\t\t  [4] Transfer " << endl;
		cout << "\t\t\t\t\t  [5] Transfer Login Reg " << endl;
		cout << "\t\t\t\t\t  [6] Main Menue " << endl;
		cout << "\t\t\t\t\t==============================================\n";
		_PerformTransactionsOptions((enTransactionOptions)_ReadTransactionsOptions());
	}
};

