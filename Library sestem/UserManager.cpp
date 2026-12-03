#include "UserManager.h"
#include "Library.h"
#include "Student.h"
#include "Teacher.h"
#include <conio.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

namespace
{
string readLine(const string& prompt)
{
	cout << prompt;
	string value;
	getline(cin >> ws, value);
	return value;
}

string readPassword(const string& prompt)
{
	cout << prompt;
	string password;
	while (true)
	{
		int key = _getch();
		if (key == '\r')
			break;
		if (key == '\b')
		{
			if (!password.empty())
				password.pop_back();
			continue;
		}
		if (key >= 32 && key <= 126)
			password.push_back(static_cast<char>(key));
	}
	cout << endl;
	return password;//返回用户输入的密码
}

int readChoice(const string& prompt)
{
	int choice;
	while (true)
	{
		cout << prompt;
		if (cin >> choice)
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return choice;
		}
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "输入无效，请输入整数。" << endl;
	}
}
}

bool UserManager::loadUsers()
{
	if (m_loaded)
		return true;
	ifstream input("users.txt");//读取用户数据文件
	if (!input.is_open())
	{
		m_loaded = true;
		return true;
	}
	size_t count;
	if (!(input >> count) || count > 1000)
	{
		cerr << "用户数据文件格式无效。" << endl;
		return false;
	}
	for (size_t i = 0; i < count; ++i)
	{
		User user;
		if (!(input >> quoted(user.username) >> quoted(user.password) >> quoted(user.role)) ||
			user.username.empty() || user.password.empty() ||
			(user.role != "admin" && user.role != "user"))
		{
			m_users.clear();
			cerr << "用户数据文件内容无效。" << endl;
			return false;
		}
		for (const User& existing : m_users)
		{
			if (existing.username == user.username)
			{
				m_users.clear();
				cerr << "用户数据文件包含重复账号。" << endl;
				return false;
			}
		}
		m_users.push_back(std::move(user));
	}
	m_loaded = true;
	return true;
}

bool UserManager::saveUsers() const//写入用户数据文件
{
	ofstream output("users.txt", ios::out | ios::trunc);
	if (!output.is_open())
	{
		cerr << "无法保存用户数据。" << endl;
		return false;
	}
	output << m_users.size() << '\n';
	for (const User& user : m_users)
		output << quoted(user.username) << ' ' << quoted(user.password) << ' '
			<< quoted(user.role) << '\n';
	return output.good();
}

bool UserManager::registerAccount(Library& library)//依赖 Library 类，注册时创建借阅人档案
{
	if (!loadUsers())
		return false;
	cout << "注册类型：1.学生/教师用户  2.管理员" << endl;
	int accountType = readChoice("请选择：");
	if (accountType != 1 && accountType != 2)
	{
		cout << "无效的账号类型。" << endl;
		return false;
	}

	string username = readLine(accountType == 1 ? "学号/工号：" : "管理员用户名：");
	if (username.empty())
	{
		cout << "账号不能为空。" << endl;
		return false;
	}
	for (const User& user : m_users)
	{
		if (user.username == username)
		{
			cout << "账号已存在。" << endl;
			return false;
		}
	}

	unique_ptr<Borrower> borrower;
	if (accountType == 1)
	{
		if (library.findBorrower(username) != nullptr)
		{
			cout << "该学号/工号已有借阅档案。" << endl;
			return false;
		}
		cout << "用户类型：1.学生  2.教师" << endl;
		int borrowerType = readChoice("请选择：");
		if (borrowerType != 1 && borrowerType != 2)
		{
			cout << "无效的用户类型。" << endl;
			return false;
		}
		string name = readLine("姓名：");
		string department = readLine("院系：");
		if (name.empty())
		{
			cout << "姓名不能为空。" << endl;
			return false;
		}
		if (borrowerType == 1)
			borrower = make_unique<Student>(username, name, department, 5);
		else
			borrower = make_unique<Teacher>(username, name, department, 10);
	}

	string password = readPassword("设置密码（至少6位）：");
	string confirmation = readPassword("再次输入密码：");
	if (password.size() < 6 || password != confirmation)
	{
		cout << "密码至少6位且两次输入必须一致。" << endl;
		return false;
	}

	bool borrowerAdded = false;
	if (borrower != nullptr)
	{
		if (!library.addBorrower(std::move(borrower)))
		{
			cout << "借阅档案创建失败。" << endl;
			return false;
		}
		borrowerAdded = true;
	}

	m_users.push_back({ username, password, accountType == 2 ? "admin" : "user" });
	if (!saveUsers())//保存
	{
		m_users.pop_back();
		// 账号未保存时撤销刚添加的借阅人档案。
		if (borrowerAdded)
			library.removeBorrower(username);
		cout << "账号保存失败。" << endl;
		return false;
	}
	cout << "注册成功，请登录。" << endl;
	return true;
}

bool UserManager::login(const Library& library)
{
	if (!loadUsers())
		return false;
	for (int attempt = 0; attempt < 3; ++attempt)
	{
		string username = readLine("账号：");
		string password = readPassword("密码：");
		for (const User& user : m_users)
		{
			if (user.username == username && user.password == password &&
				(user.role == "admin" || library.findBorrower(username) != nullptr))
			{
				m_currentUsername = user.username;
				m_currentRole = user.role;
				cout << "登录成功。" << endl;
				return true;
			}
		}
		cout << "账号或密码错误，还可尝试 " << (2 - attempt) << " 次。" << endl;
	}
	return false;
}

const string& UserManager::currentRole() const
{
	return m_currentRole;
}

const string& UserManager::currentBorrowerId() const
{
	return m_currentUsername;
}

void UserManager::changePassword()
{
	if (!loadUsers() || m_currentUsername.empty())
		return;
	for (User& user : m_users)
	{
		if (user.username != m_currentUsername)
			continue;
		if (user.password != readPassword("当前密码："))
		{
			cout << "当前密码错误。" << endl;
			return;
		}
		string newPassword = readPassword("新密码（至少6位）：");
		string confirmation = readPassword("再次输入新密码：");
		if (newPassword.size() < 6 || newPassword != confirmation)
		{
			cout << "新密码无效或两次输入不一致。" << endl;
			return;
		}
		string oldPassword = user.password;
		user.password = newPassword;
		if (saveUsers())
			cout << "密码已修改。" << endl;
		else
			user.password = oldPassword;
		return;
	}
}
