#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "Global.h"
#include "clsMainScreen.h"
class clsLoginScreen:protected clsScreen
{
private:

	static bool _Login()
	{
        short count = 0;
        bool LoginFaild = false;

        string username, password;
        do
        {

            if (LoginFaild)
            {
                cout << "\nInvlaid Username/Password!\n";
                    cout << "try again "<< count <<"/3\n\n";
            }

            cout << "Enter Username? ";
            cin >> username;

            cout << "Enter Password? ";
            cin >> password;

            CurrentUser = clsUser::Find(username, password);

            LoginFaild = CurrentUser.IsEmpty();
            count++;

            if (count >= 3)
            {
                cout << "\n\nSorry, you've used up all your attempts, Please try again later\n";
                exit(0);
                return false;
            }
        } while (LoginFaild);

        CurrentUser.RigesterLogin();
        clsMainScreen::ShowMainMeanue();
        return true;
		
	}

public:
	static void ShowLoginScreen()
	{
		system("cls");
		_HeaderScreen("\t\tLogin");
		_Login();
	}

};

