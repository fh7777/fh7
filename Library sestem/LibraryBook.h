#pragma once

#include "Resource.h"

class LibraryBook : public Resource//继承Resource类
{
private:
	std::string m_author;
	std::string m_publisher;
	std::string m_isbn;
	double m_price;
	int m_pages;

public:
	LibraryBook(const std::string& id, const std::string& title,
		const std::string& author, const std::string& publisher,
		const std::string& isbn, double price, int pages, int quantity);

	std::string getType() const override;
	void display() const override;
	void save(std::ostream& output) const override;//重写Resource类的纯虚函数save()，将图书信息保存到输出流中
	bool updateDetails(const std::string& author, const std::string& publisher,
		const std::string& isbn, double price, int pages);
};
