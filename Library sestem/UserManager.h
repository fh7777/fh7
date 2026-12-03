#pragma once

#include <string>
#include <vector>

class Library;

class UserManager
{
private:
	struct User
	{
		std::string username;
		std::string password;
		std::string role;
	};

	std::vector<User> m_users;//组合
	std::string m_currentUsername;
	std::string m_currentRole;
	bool m_loaded = false;

	bool loadUsers();
	bool saveUsers() const;

public:
	bool registerAccount(Library& library);//依赖 Library 类，注册时创建借阅人档案
	bool login(const Library& library);
	const std::string& currentRole() const;

	const std::string& currentBorrowerId() const;
	void changePassword();
};
