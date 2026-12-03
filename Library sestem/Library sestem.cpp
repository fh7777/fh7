#include "Library.h"
#include "UserManager.h"
#include <iostream>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

int main()
{
	SetConsoleCP(936);
	SetConsoleOutputCP(936);

	Library library;
	UserManager userManager;
	while (true)
	{
		cout << endl << "===== 图书管理系统 =====" << endl
			<< "1. 注册" << endl
			<< "2. 登录" << endl
			<< "0. 退出并保存" << endl
			<< "请选择操作：";

		int choice;
		if (!(cin >> choice))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "输入无效，请输入整数。" << endl;
			continue;
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if (choice == 0)
			break;
		if (choice == 1)
			userManager.registerAccount(library);
		else if (choice == 2)
		{
			if (!userManager.login(library))
			{
				cout << "登录失败。" << endl;
				continue;
			}
			while (true)
			{
				bool isAdministrator = userManager.currentRole() == "admin";
				cout << endl << (isAdministrator ? "===== 管理员服务 =====" : "===== 用户服务 =====") << endl
					<< (isAdministrator ? "1. 图书资源管理" : "1. 借阅与个人资料") << endl
					<< "2. 修改登录密码" << endl
					<< "0. 退出登录" << endl;
				int accountChoice;
				if (!(cin >> accountChoice))
				{
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					cout << "输入无效，请输入整数。" << endl;
					continue;
				}
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				if (accountChoice == 0)
					break;
				if (accountChoice == 1)
					library.runConsole(isAdministrator, userManager.currentBorrowerId());//是不是管理员，当前是谁
				else if (accountChoice == 2)
					userManager.changePassword();
				else
					cout << "无效选项，请重新选择。" << endl;
			}
		}
		else
			cout << "无效选项，请重新选择。" << endl;
	}

	return 0;
}

