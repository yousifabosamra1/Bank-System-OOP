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
#include "clsUtil.h"
using namespace std;

class clsTotalBalancesScreen:protected clsScreen
{
private:
	static void _PrintClientBalancesList(clsBankClient Client)
	{
		cout << "\t | " << left << setw(20) << Client.AccountNumber();
		cout << "| " << left << setw(42) << Client.FullName();
		cout << "| " << left << setw(25) << Client.Balance;
	}

public:
	static void TotalBalances()
	{
		vector<clsBankClient>Vclient = clsBankClient::GetClientList();
		string title = "\tTotal Balance List(";
		string head = to_string(Vclient.size()) + ") Client (s)";
		clsScreen::_HeaderScreen(title, head);
		cout << "\n\t_______________________________________________________________________________________";
		cout << "___________________\n\n";
		cout << "\t | " << left << setw(20) << "Account Number";
		cout << "| " << left << setw(42) << "Client Name";
		cout << "| " << left << setw(25) << "Balance";
		cout << "\n\t_______________________________________________________________________________________";
		cout << "___________________\n\n";

		if (Vclient.size() == 0)
		{
			cout << "\n\n\n\t\t\t\t\tThe List Client Is Empty)-\n\n";
		}
		else
		{
			for (clsBankClient c : Vclient)
			{
				_PrintClientBalancesList(c);
				cout << endl;
			}
		}
		double Total = clsBankClient::GetTotalBalances();
		cout << "\n\t_______________________________________________________________________________________";
		cout << "___________________\n\n";
		cout << "\t\t\t\t\t\t\t\t\tTotal Balances = " << Total;
		cout << "\n\t\t\t\t\t\t\t\t\t(" << clsUtil::NumberToText(Total) << ") ";
		cout << "\n\t_______________________________________________________________________________________";
		cout << "___________________\n";
	}
};

