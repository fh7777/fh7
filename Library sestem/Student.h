#include "Book.h"
#include <string>
using namespace std;
class Student
{
private:
	string m_name;
	string m_id;
	static const int MAX_BORROWED_BOOKS = 5;
	Book* m_borrowedBooks[MAX_BORROWED_BOOKS];
	int m_borrowedCount;

public:
	Student();
	Student(string name, string id);

	string getName();
	string getId();
	int getBorrowedCount();

	bool setName(string name);
	bool setId(string id);

	bool borrowBook(Book& book);
	bool returnBook(Book& book);
	void display();
};
