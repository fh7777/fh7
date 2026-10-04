#include "Book.h"
#include <iostream>
using namespace std;

Book::Book()
{
	m_title = "";
	m_author = "";
	m_publisher = "";
	m_ISBN = "";
	m_price = 0.0;
	m_pages = 0;
	m_id = "";
	m_isBorrowed = false;
}

Book::Book(string title, string author, string publisher, string ISBN, double price, int pages, string id)
{
	m_title = "";
	m_author = "";
	m_publisher = "";
	m_ISBN = "";
	m_price = 0.0;
	m_pages = 0;
	m_id = "";
	m_isBorrowed = false;
	setTitle(title);
	setAuthor(author);
	setPublisher(publisher);
	setISBN(ISBN);
	setPrice(price);
	setPages(pages);
	setId(id);
}

string Book::getTitle()
{
	return m_title;
}

string Book::getAuthor()
{
	return m_author;
}

string Book::getPublisher()
{
	return m_publisher;
}

string Book::getISBN()
{
	return m_ISBN;
}

double Book::getPrice()
{
	return m_price;
}

int Book::getPages()
{
	return m_pages;
}

string Book::getId()
{
	return m_id;
}

bool Book::getIsBorrowed()
{
	return m_isBorrowed;
}

bool Book::isValidISBN(string ISBN)
{
	if (ISBN.empty() || ISBN.length() > 8)
	{
		return false;
	}
	for (char c : ISBN)
	{
		if (c < '0' || c > '9')
		{
			return false;
		}
	}
	return true;
}

bool Book::setTitle(string title)
{
	if (title.empty()) return false;
	m_title = title;
	return true;
}

bool Book::setAuthor(string author)
{
	if (author.empty()) return false;
	m_author = author;
	return true;
}

bool Book::setPublisher(string publisher)
{
	if (publisher.empty()) return false;
	m_publisher = publisher;
	return true;
}

bool Book::setISBN(string ISBN)
{
	if (!isValidISBN(ISBN)) return false;
	m_ISBN = ISBN;
	return true;
}

bool Book::setPrice(double price)
{
	if (price < 0) return false;
	m_price = price;
	return true;
}

bool Book::setPages(int pages)
{
	if (pages <= 0) return false;
	m_pages = pages;
	return true;
}

bool Book::setId(string id)
{
	if (id.empty()) return false;
	m_id = id;
	return true;
}

bool Book::borrow()
{
	if (m_isBorrowed) return false;
	m_isBorrowed = true;
	return true;
}

bool Book::returnBook()
{
	if (!m_isBorrowed) return false;
	m_isBorrowed = false;
	return true;
}

void Book::display()
{
	cout << "Title: " << m_title << endl;
	cout << "Author: " << m_author << endl;
	cout << "Publisher: " << m_publisher << endl;
	cout << "ISBN: " << m_ISBN << endl;
	cout << "Price: RMB" << m_price << endl;
	cout << "Pages: " << m_pages << endl;
	cout << "ID: " << m_id << endl;
	if (m_isBorrowed)
	{
		cout << "Status: Borrowed" << endl;
	}
	else
	{
		cout << "Status: Available" << endl;
	}
}
