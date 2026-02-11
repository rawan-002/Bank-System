#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsUtil.h"
#include "Global.h"
#include "clsDate.h"
using namespace std;

class clsScreen
{
protected:
	static void _DrawScreenHeader(string Title, string SubTitle = "")
	{
		

		cout << "\t\t\t\t\t______________________________________";
		cout << "\n\n\t\t\t\t\t  " << Title;
		if (SubTitle != "")
		{
			cout << "\n\t\t\t\t\t  " << SubTitle;
		}
		cout << "\n\t\t\t\t\t______________________________________\n";
		cout << "\n\t\t\t\t\t User: " << CurrentUser.UserName; 
		cout << "\n\t\t\t\t\t Date: " << clsDate::DateToString(clsDate()) << endl <<endl;
	}

	static bool CheckAccessRight(clsUser::enPermissions Permession)
	{
		if (!CurrentUser.CheckAccessPermission(Permession))
		{
			cout << "\t\t\t\t\t______________________________________";
			cout << "\n\n\t\t\t\t\t  Access DENIED ! Contact Your Admin.." ;
			cout << "\n\t\t\t\t\t______________________________________\n\n";
			return false;
		}
		else
		{
			return true;
		}
	}
};

