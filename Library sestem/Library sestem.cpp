#include "Book.h"
#include "Student.h"
#include <iostream>

using namespace std;

int main()
{
	Book book("C++程序设计", "张三", "清华大学出版社",
		"12345678", 59.9, 328, "B001");
	Book secondBook("数据结构", "李四", "人民邮电出版社",
		"87654321", 49.9, 280, "B002");
	Student student("王小明", "S001");

	if (Book::isValidISBN(book.getISBN()))
	{
		cout << "ISBN验证：合法" << endl;
	}
	else
	{
		cout << "ISBN验证：不合法" << endl;
	}

	if (!book.setISBN("123456789"))
	{
		cout << "修改ISBN失败：ISBN必须不超过8位且全为数字" << endl;
	}

	book.setPrice(69.9);
	book.setPages(350);
	book.borrow();

	cout << "书名：" << book.getTitle() << endl;
	cout << "价格：" << book.getPrice() << endl;
	cout << "页数：" << book.getPages() << endl;
	book.display();

	if (student.borrowBook(book))
	{
		cout << "借阅《" << book.getTitle() << "》成功" << endl;
	}
	else
	{
		cout << "借阅《" << book.getTitle() << "》失败" << endl;
	}

	if (!student.borrowBook(book))
	{
		cout << "再次借阅《" << book.getTitle()
			<< "》失败：图书已经被借出" << endl;
	}

	if (student.borrowBook(secondBook))
	{
		cout << "借阅《" << secondBook.getTitle() << "》成功" << endl;
	}

	student.display();

	if (student.returnBook(book))
	{
		cout << "归还《" << book.getTitle() << "》成功" << endl;
	}
	cout << "归还后状态："
		<< (book.getIsBorrowed() ? "已借出" : "可借") << endl;

	return 0;
}

