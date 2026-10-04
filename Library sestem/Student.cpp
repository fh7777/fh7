#include "Student.h"
#include <iostream>

using namespace std;

Student::Student()
{
	m_name = "";
	m_id = "";
	m_borrowedCount = 0;
	for (int i = 0; i < MAX_BORROWED_BOOKS; ++i)
	{
		m_borrowedBooks[i] = nullptr;
	}
}

Student::Student(string name, string id)
{
	m_name = "";
	m_id = "";
	m_borrowedCount = 0;
	for (int i = 0; i < MAX_BORROWED_BOOKS; ++i)
	{
		m_borrowedBooks[i] = nullptr;
	}
	setName(name);
	setId(id);
}

string Student::getName()
{
	return m_name;
}

string Student::getId()
{
	return m_id;
}

int Student::getBorrowedCount()
{
	return m_borrowedCount;
}

bool Student::setName(string name)
{
	if (name.empty()) return false;
	m_name = name;
	return true;
}

bool Student::setId(string id)
{
	if (id.empty()) return false;
	m_id = id;
	return true;
}

bool Student::borrowBook(Book& book)
{
	if (m_name.empty() || m_id.empty()) return false;
	if (m_borrowedCount >= MAX_BORROWED_BOOKS) return false;
	if (book.getIsBorrowed()) return false;

	if (book.borrow())
	{
		m_borrowedBooks[m_borrowedCount] = &book;
		++m_borrowedCount;
		return true;
	}
	return false;
}

bool Student::returnBook(Book& book)
{
	int index = 0;

	while (index < m_borrowedCount &&
		   m_borrowedBooks[index] != &book)
	{
		++index;
	}

	if (index == m_borrowedCount || !book.returnBook())
	{
		return false;
	}

	for (int i = index + 1; i < m_borrowedCount; ++i)
	{
		m_borrowedBooks[i - 1] = m_borrowedBooks[i];
	}

	--m_borrowedCount;
	m_borrowedBooks[m_borrowedCount] = nullptr;

	return true;
}

void Student::display()
{
	cout << "Student ID: " << m_id << endl;
	cout << "Student Name: " << m_name << endl;
	cout << "Borrowed books: " << m_borrowedCount << endl;
}
