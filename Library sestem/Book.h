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
	int m_pages;
	string m_id;
	bool m_isBorrowed;

public:
	//构造函数
	Book();
	Book(string title, string author, string publisher, string ISBN, double price, int pages, string id);
	//获取
	string getTitle();
	string getAuthor();
	string getPublisher();
	string getISBN();
	double getPrice();
	int getPages();
	string getId();
	bool getIsBorrowed();
	static bool isValidISBN(string ISBN);
    //设置
	bool setTitle(string title);
	bool setAuthor(string author);
	bool setPublisher(string publisher);
	bool setISBN(string ISBN);
	bool setPrice(double price);
	bool setPages(int pages);
	bool setId(string id);
	bool borrow();
	bool returnBook();
	//展示
	void display();
};

