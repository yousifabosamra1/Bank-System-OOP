#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <fstream>
#include "clsDate.h"
#include "clsUtil.h"

using namespace std;

class clsUser : public clsPerson
{
private:

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;
	bool _MarkForDelete = false;

	
	struct stRegisterLogin;

	static stRegisterLogin _ConvertLineToFileLogin(string Line, string s = "~")
	{
		vector<string>vLogin = clsString::Split(Line, s);
		stRegisterLogin Reg;

		Reg.DataTime = vLogin[0];
		Reg.UserName = vLogin[1];
		Reg.Password = clsUtil::DecryptText(vLogin[2]);
		Reg.Premissions = stoi(vLogin[3]);

		return Reg;

	}

	static vector<stRegisterLogin> _LoadRegisterUsersDataFromFile()
	{
		vector<stRegisterLogin>vLogin;
		fstream Myfile;
		Myfile.open("LoginFile.txt", ios::in);

		if (Myfile.is_open())
		{
			string Line;
			stRegisterLogin Login;
			while (getline(Myfile, Line))
			{
				Login = _ConvertLineToFileLogin(Line);
				vLogin.push_back(Login);
			}
			Myfile.close();
		}
		return vLogin;
	}

	static clsUser _GetEmpty()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static clsUser _ConvertLineToObject(string Line, string seprator = "~")
	{
		vector<string>vclient = clsString::Split(Line, seprator);
		return clsUser(enMode::UpdateMode, vclient[0], vclient[1], vclient[2], vclient[3], vclient[4], clsUtil::DecryptText(vclient[5]), stoi(vclient[6]));
	}

	static string _ConvertObjectToLine(clsUser c, string s = "~")
	{
		string line = "";
		line += c.FristName + s;
		line += c.LastName + s;
		line += c.Email + s;
		line += c.Phone + s;
		line += c.UserName + s;
		line += clsUtil::EncryptText(c.Password) + s;
		line += to_string(c.Permissions);

		return line;
	}

	static vector<clsUser> _LoadUsersDataFromFile()
	{
		vector<clsUser>_vUser;
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);

		if (Myfile.is_open())
		{
			string Line;
			while (getline(Myfile, Line))
			{
				clsUser User = _ConvertLineToObject(Line);
		
				_vUser.push_back(User);
			
			}
			Myfile.close();
		}
		return _vUser;
	}

	static void _SaveUsersDateToFile(vector<clsUser>vUser)
	{
		fstream myfile;
		myfile.open("Users.txt", ios::out);
		string dataline;
		if (myfile.is_open())
		{
			for (clsUser u : vUser)
			{
				dataline = _ConvertObjectToLine(u);
				myfile << dataline << endl;
			}
			myfile.close();
		}
	}

	static void _SaveUsersDataToFileAfterDeleted(vector<clsUser>vUser)
	{
		fstream myfile;
		myfile.open("Users.txt", ios::out);
		string DataLine;
		if (myfile.is_open())
		{
			for (clsUser u : vUser)
			{
				if (u.MarkForDelete() == false)
				{
					DataLine = _ConvertObjectToLine(u);
					myfile << DataLine << endl;
				}

			}
			myfile.close();
		}
	}

	void _Update()
	{
		vector<clsUser>vUser;
		vUser = _LoadUsersDataFromFile();

		for (clsUser& u : vUser)
		{
			if (u.UserName == _UserName)
			{
				u = *this;
				break;
			}
		}
		_SaveUsersDateToFile(vUser);
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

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

	string _MakeLineToFileLogin(string s="~")
	{
		string Line = "";
		Line += clsDate::GetSystemDateTimeString() + s;
		Line += UserName + s;
		Line += clsUtil::EncryptText(Password) + s;
		Line += to_string(Permissions);
		return Line;
	}

public:
	enum enPermissions {
		eAll = -1,
		eListClients = 1,
		eAddNewClient = 2,
		eDeleteClient = 4,
		eUpdateClients = 8,
		eFindClient = 16,
		eTranactions = 32,
		eManageUsers = 64,
		eRegisterLogin=128
	};

	struct stRegisterLogin
	{
		string DataTime;
		string UserName;
		string Password;
		int Premissions;

	};

	clsUser(enMode mode, string fristname, string lastname, string email , string phone,
		string username, string password, int permissions) :clsPerson(fristname, lastname, email, phone)
	{
		_Mode = mode;
		_UserName = username;
		_Password = password;
		_Permissions = permissions;
	}

	
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	void setusername(string username)
	{
		_UserName = username;
	}
	string getusername()
	{
		return _UserName;
	}
	__declspec(property(get = getusername, put = setusername))string UserName;

	void setpassword(string password)
	{
		_Password = password;
	}
	string getpassword()
	{
		return _Password;
	}
	__declspec(property(get = getpassword, put = setpassword))string Password;

	void setpermissions(int permissions)
	{
		_Permissions = permissions;
	}
	int getpermissions()
	{
		return _Permissions;
	}
	__declspec(property(get = getpermissions, put = setpermissions))int Permissions;

	bool MarkForDelete()
	{
		return _MarkForDelete;
	}

	static clsUser Find(string username)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);
		if (Myfile.is_open())
		{
			string Line;
			while (getline(Myfile, Line))
			{
				clsUser User = _ConvertLineToObject(Line);
				if (User.UserName == username)
				{
					Myfile.close();
					return User;
				}

			}
			Myfile.close();
		}
		return _GetEmpty();
	}
	static clsUser Find(string username,string password)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);
		if (Myfile.is_open())
		{
			string Line;
			while (getline(Myfile, Line))
			{
				clsUser User = _ConvertLineToObject(Line);
				if (User.UserName == username&&User.Password==password)
				{
					Myfile.close();
					return User;
				}

			}
			Myfile.close();
		}
		return _GetEmpty();
	}

	void Print()
	{
		cout << "\n****************************************\n";
		cout << "\t\tUsers Card";
		cout << "\n****************************************\n";
		cout << "FristName : " << FristName;
		cout << "\nLastName : " << LastName;
		cout << "\nFullName : " << FullName();
		cout << "\nEmail : " << Email;
		cout << "\nPhone : " << Phone;
		cout << "\nUserName : " << UserName;
		cout << "\nPassword : " << Password;
		cout << "\nPermissions : " << Permissions;
		cout << "\n****************************************\n";
	}

	static bool IsUserExit(string username)
	{
		clsUser User = clsUser::Find(username);
		return (!User.IsEmpty());
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSuccseded = 1, svFaildAccountNumberExits };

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
			if (clsUser::IsUserExit(_UserName))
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

	static clsUser GetAddNewUserObject(string user)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", user, "", 0);
	}

	bool Deleted()
	{
		vector < clsUser>_vUser;
		_vUser = _LoadUsersDataFromFile();

		for (clsUser& u : _vUser)
		{
			if (u.UserName == _UserName)
			{
				u._MarkForDelete = true;
				break;
			}
		}
		_SaveUsersDataToFileAfterDeleted(_vUser);
		*this = _GetEmpty();
		return true;
	}

	static vector<clsUser>GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	 bool CheckAccessPermission(enPermissions permission)
	{
		if (this->Permissions == enPermissions::eAll)
			return true;

		if ((permission & this->Permissions) == permission)
			return true;
		else
			return false;

	}

	 void RigesterLogin()
	 {
		 fstream myfile;

		 string stLine = _MakeLineToFileLogin();
		 myfile.open("LoginFile.txt", ios::out | ios::app);
		 if (myfile.is_open())
		 {
			 myfile << stLine << endl;
			 myfile.close();
		 }
	 }
	 
	 static vector<stRegisterLogin> GetRegisterFromFile()
	 {
		 return _LoadRegisterUsersDataFromFile();
	 }
};

