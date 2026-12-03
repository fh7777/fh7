#pragma once

#include <iosfwd>
#include <string>

class Resource
{
protected:
	std::string m_id;
	std::string m_title;
	int m_quantity;
	int m_borrowedCount;

public:
	Resource(const std::string& id, const std::string& title, int quantity);
	virtual ~Resource() = default;//虚析构函数 外面用 unique_ptr<Resource> 存子类对象，删除时通过基类指针，析构不是虚的就只调基类析构，子类的 string 成员泄漏。

	const std::string& getId() const;
	const std::string& getTitle() const;
	int getQuantity() const;
	int getAvailableQuantity() const;
	int getBorrowedCount() const;
	bool updateCommonInfo(const std::string& title, int quantity);
	bool addQuantity(int count);
	bool reduceQuantity(int count);
	bool borrow();
	bool returnResource();

	virtual std::string getType() const = 0;
	virtual void display() const = 0;
	virtual void save(std::ostream& output) const = 0;//纯虚函数

};
