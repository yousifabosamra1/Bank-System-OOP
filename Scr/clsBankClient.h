#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "clsString.h"
#include "clsPerson.h"
using namespace std;

class clsBankClient : public clsPerson
{
private:
	string _AccountNumber;
	string _PinCode;
	double _Balance = 0;
	bool _MarkForDelete = false;

	enum enMode { EmptyMode = 0, UpdateMode = 1,AddNewMode=2 };
	enMode _Mode;

	static clsBankClient _ConvertLineToObject(string Line, string seprator = "~")
	{
		vector<string>vclient = clsString::Split(Line, seprator);
		return clsBankClient(enMode::UpdateMode, vclient[0], vclient[1], vclient[2], vclient[3], vclient[4], vclient[5], stod(vclient[6]));
	}

	static clsBankClient _GetEmpty()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static string _ConvertObjectToLine(clsBankClient c, string s = "~")
	{
		string line = "";
		line += c.FristName + s;
		line += c.LastName + s;
		line += c.Email + s;
		line += c.Phone + s;
		line += c.AccountNumber() + s;
		line += c.PinCode + s;
		line += to_string(c.Balance);

		return line;
	}

	static vector<clsBankClient> _LoadClientDataFromFile()
	{
		vector<clsBankClient>_Vclient;
		fstream Myfile;
		Myfile.open("Client.txt", ios::in);

		if (Myfile.is_open())
		{
			string Line;
			while (getline(Myfile, Line))
			{
				clsBankClient Client = _ConvertLineToObject(Line);
				_Vclient.push_back(Client);
			}
			Myfile.close();
		}
		return _Vclient;
	}

	static void _SaveClientDateToFile(vector<clsBankClient>vclient)
	{
		fstream myfile;
		myfile.open("Client.txt", ios::out);
		string dataline;
		if (myfile.is_open())
		{
			for (clsBankClient c : vclient)
			{
				dataline = _ConvertObjectToLine(c);
				myfile << dataline << endl;
			}
			myfile.close();
		}
	}

	static void _SaveClientDataToFileAfterDeleted(vector<clsBankClient>Vclient)
	{
		fstream myfile;
		myfile.open("Client.txt", ios::out);
		string DataLine;
		if (myfile.is_open())
		{
			for (clsBankClient c : Vclient)
			{
				if (c.MarkForDelete() == false)
				{
					DataLine = _ConvertObjectToLine(c);
					myfile << DataLine << endl;
				}

			}
			myfile.close();
		}
	}

	void _Update()
	{
		vector<clsBankClient>vclient;
		vclient = _LoadClientDataFromFile();
		
		for (clsBankClient& c : vclient)
		{
			if (c.AccountNumber() == AccountNumber())
			{
				c = *this;
				break;
			}
		}
		_SaveClientDateToFile(vclient);
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Client.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertObjectToLine(*this));
	}

	 static string _MakeLineToFileTransferLogin(double amount,clsBankClient Client1,clsBankClient Client2, string username, string s = "~")
	{
		string Line = "";
		Line += clsDate::GetSystemDateTimeString() + s;
		Line += Client1.AccountNumber() + s;
		Line += Client2.AccountNumber() + s;
		Line += to_string(amount) + s;
		Line += to_string(Client1.Balance) + s;
		Line += to_string(Client2.Balance) + s;
		Line += username;
		return Line;
	}

	 struct stTrnsferLogRecord;

	 static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "~")
	 {
		 stTrnsferLogRecord TrnsferLogRecord;

		 vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
		 TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
		 TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
		 TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
		 TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
		 TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
		 TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
		 TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];

		 return TrnsferLogRecord;

	 }

public:
	struct stTrnsferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float srcBalanceAfter;
		float destBalanceAfter;
		string UserName;

	};


	clsBankClient(enMode mode, string fristname, string lastname, string email, string phone, string accountnumber,
		string pincode, double balance) :clsPerson(fristname, lastname, email, phone)
	{
		_Mode = mode;
		_AccountNumber = accountnumber;
		_PinCode = pincode;
		_Balance = balance;
	}
	string AccountNumber()
	{
		return _AccountNumber;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	void setpincode(string pincode)
	{
		_PinCode = pincode;
	}
	string getPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = getPinCode, put = setpincode))string PinCode;

	void setbalance(double balance)
	{
		_Balance = balance;
	}
	double getBalance()
	{
		return _Balance;
	}
	__declspec(property(get = getBalance, put = setbalance))double Balance;

	bool MarkForDelete()
	{
		return _MarkForDelete;
	}

	void Print()
	{
		cout << "\n****************************************\n";
		cout << "\t\tClient Card";
		cout << "\n****************************************\n";
		cout << "FristName : " << FristName;
		cout << "\nLastName : " << LastName;
		cout << "\nFullName : " << FullName();
		cout << "\nEmail : " << Email;
		cout << "\nPhone : " << Phone;
		cout << "\nAcc Number : " << AccountNumber();
		cout << "\nPinCode : " << PinCode;
		cout << "\nAccount Balance : " << Balance;
		cout << "\n****************************************\n";
	}

	static clsBankClient Find(string accountnumber)
	{
		fstream Myfile;
		Myfile.open("Client.txt", ios::in);
		if (Myfile.is_open())
		{
			string Line;
			while (getline(Myfile, Line))
			{
				clsBankClient Client = _ConvertLineToObject(Line);
				if (Client.AccountNumber() == accountnumber)
				{
					Myfile.close();
					return Client;
				}

			}
			Myfile.close();
		}
		return _GetEmpty();
	}
	static clsBankClient Find(string accountnumber,string pincode)
	{
		fstream Myfile;
		Myfile.open("Client.txt", ios::in);
		if (Myfile.is_open())
		{
			string Line;
			while (getline(Myfile, Line))
			{
				clsBankClient Client = _ConvertLineToObject(Line);
				if (Client.AccountNumber() == accountnumber&& Client.PinCode==pincode)
				{
					Myfile.close();
					return Client;
				}

			}
			Myfile.close();
		}
		return _GetEmpty();
	}
	static bool IsClientExit(string accountnumber)
	{
		clsBankClient Client = clsBankClient::Find(accountnumber);
		return (!Client.IsEmpty());
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSuccseded = 1 , svFaildAccountNumberExits};

	enSaveResults SaveModeResult()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			return enSaveResults::svFaildEmptyObject;
		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResults::svSuccseded;
			break;
		}
		case enMode::AddNewMode:
		{
			if (clsBankClient::IsClientExit(_AccountNumber))
			{
				return enSaveResults::svFaildAccountNumberExits;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSuccseded;
			}
		}
		}
	}

	static clsBankClient GetAddNewclientObject(string acc)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", acc, "", 0);
	}

	bool Deleted()
	{
		vector < clsBankClient>_Vclient;
		_Vclient = _LoadClientDataFromFile();

		for (clsBankClient& c : _Vclient)
		{
			if (c.AccountNumber() == _AccountNumber)
			{
				c._MarkForDelete = true;
				break;
			}
		}
		_SaveClientDataToFileAfterDeleted(_Vclient);
		*this = _GetEmpty();
		return true;
	}

	static vector<clsBankClient>GetClientList()
	{
		return _LoadClientDataFromFile();
	}

	static double GetTotalBalances()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientList();

		double TotalBalances = 0;

		for (clsBankClient Client : vClients)
		{

			TotalBalances += Client.Balance;
		}

		return TotalBalances;

	}

	void Deposit(double balance)
	{
		_Balance += balance;
		SaveModeResult();
	}

	bool Withdraw(double balance)
	{
		if (balance > _Balance)
		{
			return false;
		}
		else
		{
			_Balance -= balance;
			SaveModeResult();
		}
		
	}

	static void RigesterTransfer(double amount, clsBankClient Client1, clsBankClient Client2, string username)
	{
		fstream myfile;

		string stLine = _MakeLineToFileTransferLogin(amount, Client1,Client2, username);
		myfile.open("TransferLogin.txt", ios::out | ios::app);
		if (myfile.is_open())
		{
			myfile << stLine << endl;
			myfile.close();
		}
	}

	static  vector <stTrnsferLogRecord> GetTransfersLogList()
	{
		vector <stTrnsferLogRecord> vTransferLogRecord;

		fstream MyFile;
		MyFile.open("TransferLogin.txt", ios::in);

		if (MyFile.is_open())
		{

			string Line;

			stTrnsferLogRecord TransferRecord;

			while (getline(MyFile, Line))
			{

				TransferRecord = _ConvertTransferLogLineToRecord(Line);

				vTransferLogRecord.push_back(TransferRecord);

			}

			MyFile.close();

		}

		return vTransferLogRecord;

	}

};