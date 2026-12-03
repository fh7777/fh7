#pragma once

#include <iosfwd>
#include <string>
#include <vector>

class Resource;

class Borrower
{
protected:
	std::string m_id;
	std::string m_name;
	std::string m_department;
	int m_maxBorrowCount;

public:
	Borrower(const std::string& id, const std::string& name,
		const std::string& department, int maxBorrowCount);
	virtual ~Borrower() = default;

	const std::string& getId() const;
	const std::string& getName() const;
	const std::string& getDepartment() const;
	int getMaxBorrowCount() const;
	bool updateInfo(const std::string& name, const std::string& department,
		int maxBorrowCount);
	void displayBorrowedResources(const std::vector<const Resource*>& resources) const;//依赖Resource类

	virtual std::string getType() const = 0;//纯虚函数，返回借阅人类型
	virtual void save(std::ostream& output) const = 0;//虚函数
};
