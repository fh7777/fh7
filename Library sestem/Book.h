#pragma once
#include <string>
using namespace std;
class Book
{
private:
	string m_title;
	string m_author;
	string m_publisher;
	string m_ISBN;
	double m_price;
	string m_id;
	bool m_isBorrowed;

public:
	//构造函数
	Book();
	Book(string title, string author, string publisher, string ISBN, double price, string id);
	//获取
	string getTitle();
	string getAuthor();
	string getPublisher();
	string getISBN();
	double getPrice();
	string getId();
	bool getIsBorrowed();
    //设置
	void setTitle(string title);
	void setAuthor(string author);
	void setPublisher(string publisher);
	void setISBN(string ISBN);
	void setPrice(double price);
	void setId(string id);
	void setIsBorrowed(bool isBorrowed);
	//展示
	void display();
};

