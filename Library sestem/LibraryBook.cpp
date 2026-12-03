#include "LibraryBook.h"
#include <iomanip>
#include <iostream>

LibraryBook::LibraryBook(const std::string& id, const std::string& title,
	const std::string& author, const std::string& publisher,
	const std::string& isbn, double price, int pages, int quantity)
	: Resource(id, title, quantity), m_author(author), m_publisher(publisher),
	  m_isbn(isbn), m_price(price), m_pages(pages)
{
}

std::string LibraryBook::getType() const//getType()的实现，返回图书类型
{
	return "一般图书";
}

void LibraryBook::display() const//虚函数display()的实现，输出图书的详细信息
{
	std::cout << "类型：" << getType() << '\n'
		<< "编号：" << getId() << '\n'
		<< "书名：" << getTitle() << '\n'
		<< "作者：" << m_author << '\n'
		<< "出版社：" << m_publisher << '\n'
		<< "ISBN：" << m_isbn << '\n'
		<< "价格：" << m_price << '\n'
		<< "页数：" << m_pages << '\n'
		<< "总数量：" << getQuantity() << '\n'
		<< "可借数量：" << getAvailableQuantity() << '\n';
}

void LibraryBook::save(std::ostream& output) const//虚函数save()的实现，保存图书数据到输出流
{
	output << "BOOK " << std::quoted(getId()) << ' '
		<< std::quoted(getTitle()) << ' ' << getQuantity() << ' '
		<< std::quoted(m_author) << ' ' << std::quoted(m_publisher) << ' '
		<< std::quoted(m_isbn) << ' ' << m_price << ' ' << m_pages << '\n';
}

bool LibraryBook::updateDetails(const std::string& author, const std::string& publisher,
	const std::string& isbn, double price, int pages)
{
	if (author.empty() || publisher.empty() || isbn.empty() || price < 0 || pages <= 0)
		return false;
	m_author = author;
	m_publisher = publisher;
	m_isbn = isbn;
	m_price = price;
	m_pages = pages;
	return true;
}
