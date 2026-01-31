#pragma once
#include <iostream>
using namespace std;

class clsPerson
{
	string _FristName;
	string _LastName;
	string _Email;
	string _Phone;

public:

	clsPerson(string fristname, string lastname, string email, string phone)
	{
		_FristName = fristname;
		_LastName = lastname;
		_Email = email;
		_Phone = phone;
	}

	void setfristname(string fristname)
	{
		_FristName = fristname;
	}
	string GetFristName()
	{
		return _FristName;
	}
	__declspec(property(get = GetFristName, put = setfristname)) string FristName;

	void setlastname(string lastname)
	{
		_LastName = lastname;
	}
	string GetLastName()
	{
		return _LastName;
	}
	__declspec(property(get = GetLastName, put = setlastname)) string LastName;

	string FullName()
	{
		return _FristName + " " + _LastName;
	}
	void setemail(string email)
	{
		_Email = email;
	}
	string GetEmail()
	{
		return _Email;
	}
	__declspec(property(get = GetEmail, put = setemail)) string Email;

	void setphone(string phone)
	{
		_Phone = phone;
	}
	string GetPhone()
	{
		return _Phone;
	}
	__declspec(property(get = GetPhone, put = setphone)) string Phone;

	void Print()
	{
		cout << "\nInfo:";
		cout << "\n___________________";
		cout << "\nFirstName: " << _FristName;
		cout << "\nLastName : " << _LastName;
		cout << "\nFull Name: " << FullName();
		cout << "\nEmail    : " << _Email;
		cout << "\nPhone    : " << _Phone;
		cout << "\n___________________\n";

	}
};

