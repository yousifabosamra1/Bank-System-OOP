#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsMainScreen.h"
#include "clsScreen.h"
using namespace std;

class clsClientListScreen :protected clsScreen
{
private:
	static void PrintClientInList(clsBankClient Client)
	{
		cout  << "\t| " << left << setw(18) << Client.AccountNumber();
		cout << "| " << left << setw(22) << Client.FullName();
		cout << "| " << left << setw(18) << Client.Email;
		cout << "| " << left << setw(15) << Client.Phone;
		cout << "| " << left << setw(10) << Client.PinCode;
		cout << "| " << left << setw(10) << Client.Balance;
	}

public:
	static void ShowClientList()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eListClients))
		{
			return;
		}

		vector<clsBankClient>Vclient = clsBankClient::GetClientList();
		string title = "\tClient List(";
		string head = to_string(Vclient.size()) + ") Client (s)";
		clsScreen::_HeaderScreen(title, head);
		
		cout << "\n\t________________________________________________________________________";
		cout << "_________________________________\n\n";
		cout << "\t| " << left << setw(18) << "Account Number";
		cout << "| " << left << setw(22) << "Client Name";
		cout << "| " << left << setw(18) << "Email";
		cout << "| " << left << setw(15) << "Phone";
		cout << "| " << left << setw(10) << "PineCode";
		cout << "| " << left << setw(10) << "Balance";
		cout<< "\n\t________________________________________________________________________";
		cout << "_________________________________\n";

		if (Vclient.size() == 0)
		{
			cout << "\n\n\n\t\t\t\t\tThe List Client Is Empty)-\n\n";

		}
		else
		{
			for (clsBankClient c : Vclient)
			{
				PrintClientInList(c);
				cout << endl;
			}
		}
		cout << "\n\t________________________________________________________________________";
		cout << "_________________________________\n";
	}
};

