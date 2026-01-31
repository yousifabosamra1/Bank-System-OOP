#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include <iomanip>
#include <vector>
#include "clsString.h"
class clsTransferLoginRegisters:protected clsScreen
{
private:
	static void PrintList(clsBankClient::stTrnsferLogRecord Log)
	{
		cout << "\t| " << left << setw(30) << Log.DateTime;
		cout << "| " << left << setw(10) << Log.SourceAccountNumber;
		cout << "| " << left << setw(10) << Log.DestinationAccountNumber;
		cout << "| " << left << setw(10) << Log.Amount;
		cout << "| " << left << setw(10) << Log.srcBalanceAfter;
		cout << "| " << left << setw(10) << Log.destBalanceAfter;
		cout << "| " << left << setw(10) << Log.UserName;
	}

public:

	static void ShowTransferLoginScreen()
	{
		vector< clsBankClient::stTrnsferLogRecord>vTrans = clsBankClient::GetTransfersLogList();
		string title = "\tTransfer Log List(";
		string head = to_string(vTrans.size()) + ") Trans (s)";
		clsScreen::_HeaderScreen(title, head);

		cout << "\n\t_____________________________________________________________________________________________________\n\n";
		cout << "\t| " << left << setw(30) << "Date/Time";
		cout << "| " << left << setw(10) << "s.Acc";
		cout << "| " << left << setw(10) << "d.Acc";
		cout << "| " << left << setw(10) << "Amount";
		cout << "| " << left << setw(10) << "s.Balance";
		cout << "| " << left << setw(10) << "d.Balance";
		cout << "| " << left << setw(10) << "User";
		cout << "\n\t_____________________________________________________________________________________________________\n";
		if (vTrans.size() == 0)
		{
			cout << "\t\t\t\tNo Logins Available In the System!";
		}else
			for (clsBankClient::stTrnsferLogRecord Record : vTrans)
			{
				PrintList(Record);
				cout << endl;
			}
		cout << "\n\t_____________________________________________________________________________________________________\n";

	}
};

