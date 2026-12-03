#include "Library.h"
#include "ElectronicResource.h"
#include "LibraryBook.h"
#include "Magazine.h"
#include "Student.h"
#include "Teacher.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <utility>

using namespace std;

static string readText(const string& prompt)
{
	cout << prompt;
	string value;
	getline(cin >> ws, value);
	return value;
}

static int readInt(const string& prompt)
{
	int value;
	while (true)
	{
		cout << prompt;
		if (cin >> value)
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return value;
		}
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "输入无效，请输入整数。" << endl;
	}
}

static unique_ptr<Resource> readResource(istream& input)
{
	string type;
	string id;
	string title;
	int quantity;
	if (!(input >> type >> quoted(id) >> quoted(title) >> quantity) || quantity <= 0)
		return nullptr;

	if (type == "BOOK")
	{
		string author;
		string publisher;
		string isbn;
		double price;
		int pages;
		if (!(input >> quoted(author) >> quoted(publisher) >> quoted(isbn) >> price >> pages))
			return nullptr;
		return make_unique<LibraryBook>(id, title, author, publisher, isbn, price, pages, quantity);
	}
	if (type == "MAGAZINE")
	{
		string publisher;
		int issue;
		string publishDate;
		if (!(input >> quoted(publisher) >> issue >> quoted(publishDate)))
			return nullptr;
		return make_unique<Magazine>(id, title, publisher, issue, publishDate, quantity);
	}
	if (type == "ELECTRONIC")
	{
		string format;
		string url;
		if (!(input >> quoted(format) >> quoted(url)))
			return nullptr;
		return make_unique<ElectronicResource>(id, title, format, url, quantity);
	}
	return nullptr;
}

static unique_ptr<Borrower> readBorrower(istream& input)
{
	string type;
	string id;
	string name;
	string department;
	int maxBorrowCount;
	if (!(input >> type >> quoted(id) >> quoted(name) >> quoted(department) >> maxBorrowCount) ||
		id.empty() || name.empty() || maxBorrowCount <= 0)
		return nullptr;

	if (type == "STUDENT")
		return make_unique<Student>(id, name, department, maxBorrowCount);
	if (type == "TEACHER")
		return make_unique<Teacher>(id, name, department, maxBorrowCount);
	return nullptr;
}

Library::Library()
{
	loadData();
}

Library::~Library()
{
	saveData();
}

void Library::loadData()
{
	ifstream input("library_data.txt");//读取图书馆数据文件
	if (!input.is_open())
		return;

	auto clearLoadedData = [this]()
	{
		m_resources.clear();
		m_borrowers.clear();
		m_loans.clear();
	};

	string header;
	int version;
	size_t resourceCount;
	if (!(input >> header >> version) || header != "LIBRARY_DATA" ||
		(version != 1 && version != 2) ||
		!(input >> resourceCount) || resourceCount > 100000)
	{
		
		m_loadFailed = true;
		cerr << "数据文件格式无效，未加载保存数据。" << endl;
		input.close();
		return;
	}

	for (size_t i = 0; i < resourceCount; ++i)
	{
		unique_ptr<Resource> resource = readResource(input);
		if (!resource || !addResource(std::move(resource)))
		{
			
			m_loadFailed = true;
			clearLoadedData();
			cerr << "资源数据无效，已放弃加载保存数据。" << endl;
			input.close();
			return;
		}
	}

	size_t borrowerCount;
	if (!(input >> borrowerCount) || borrowerCount > MAX_BORROWERS)//超过最多
	{
		
		m_loadFailed = true;
		clearLoadedData();
		cerr << "借阅人数据无效，已放弃加载保存数据。" << endl;
		input.close();
		return;
	}
	for (size_t i = 0; i < borrowerCount; ++i)
	{
		unique_ptr<Borrower> borrower;
		if (version == 1)
		{
			string id;
			string name;
			if (input >> quoted(id) >> quoted(name))
				borrower = make_unique<Student>(id, name, "", 5);
		}
		else
		{
			borrower = readBorrower(input);
		}
		if (!borrower || !addBorrower(std::move(borrower)))
		{
			
			m_loadFailed = true;
			clearLoadedData();
			cerr << "借阅人数据无效，已放弃加载保存数据。" << endl;
			input.close();
			return;
		}
	}

	size_t loanCount;
	if (!(input >> loanCount) || loanCount > MAX_LOANS)//超过最大借阅记录限制
	{
		
		m_loadFailed = true;
		clearLoadedData();
		cerr << "借阅数据无效，已放弃加载保存数据。" << endl;
		input.close();
		return;
	}
	for (size_t i = 0; i < loanCount; ++i)
	{
		string studentId;
		string resourceId;
		if (!(input >> quoted(studentId) >> quoted(resourceId)) ||
			!borrowResource(studentId, resourceId))
		{
			
			m_loadFailed = true;
			clearLoadedData();
			cerr << "借阅数据无效，已放弃加载保存数据。" << endl;
			input.close();
			return;
		}
	}

	input.close();
}

void Library::saveData() const
{
	
	if (m_loadFailed)
	{
		cerr << "检测到原数据文件无效，本次退出不覆盖，避免数据丢失。" << endl;
		return;
	}
	ofstream output("library_data.txt", ios::out | ios::trunc);//数据写入
	if (!output.is_open())
	{
		cerr << "无法打开数据文件，数据未保存。" << endl;
		return;
	}

	output << "LIBRARY_DATA 2\n" << m_resources.size() << '\n';
	for (const auto& resource : m_resources)
		resource->save(output);//调用虚函数save()写资源，多态

	output << m_borrowers.size() << '\n';
	for (const auto& borrower : m_borrowers)
		borrower->save(output);//调用虚函数save()

	output << m_loans.size() << '\n';
	for (const LoanRecord& loan : m_loans)
		output << quoted(loan.borrowerId) << ' '
			<< quoted(loan.resource->getId()) << '\n';

	output.close();
}

bool Library::addResource(unique_ptr<Resource> resource)
{
	if (resource == nullptr || resource->getId().empty() ||
		resource->getTitle().empty() || resource->getQuantity() <= 0 ||
		findResource(resource->getId()) != nullptr)
		return false;
	m_resources.push_back(std::move(resource));
	return true;
}

Resource* Library::findResource(const string& id) const//找资源
{
	for (const auto& resource : m_resources)
	{
		if (resource->getId() == id)
			return resource.get();
	}
	return nullptr;
}

bool Library::removeResource(const string& id)//删除资源
{
	
	Resource* resource = findResource(id);
	if (resource == nullptr)
		return false;
	if (resource->getBorrowedCount() > 0)
		return false;
	for (const LoanRecord& loan : m_loans)
		if (loan.resource == resource)
			return false;
	for (auto item = m_resources.begin(); item != m_resources.end(); ++item)
	{
		if (item->get() == resource)
		{
			m_resources.erase(item);//vector 删除元素，unique_ptr 随之析构，内存自动释放
			return true;
		}
	}
	return false;
}

void Library::displayResource(const string& id) const
{
	Resource* resource = findResource(id);
	if (resource == nullptr)
		cout << "未找到该资源。" << endl;
	else
		resource->display();//调用虚函数display()
}

void Library::displayAllResources() const
{
	if (m_resources.empty())
	{
		cout << "当前没有资源。" << endl;
		return;
	}
	for (const auto& resource : m_resources)
	{
		cout << "------------------------------" << endl;
		resource->display();//多态调用虚函数display()，输出全部资源的详细信息
	}
}

bool Library::addBorrower(unique_ptr<Borrower> borrower)
{
	if (borrower == nullptr || borrower->getId().empty() || borrower->getName().empty() ||
		borrower->getMaxBorrowCount() <= 0 || m_borrowers.size() >= MAX_BORROWERS ||
		findBorrower(borrower->getId()) != nullptr)
		return false;
	m_borrowers.push_back(std::move(borrower));
	return true;
}

bool Library::removeBorrower(const string& id)
{
	
	for (auto borrower = m_borrowers.begin(); borrower != m_borrowers.end(); ++borrower)
	{
		if ((*borrower)->getId() == id)
		{
			m_borrowers.erase(borrower);
			return true;
		}
	}
	return false;
}

Borrower* Library::findBorrower(const string& id) const//找借阅人
{
	for (const auto& borrower : m_borrowers)
	{
		if (borrower->getId() == id)
			return borrower.get();
	}
	return nullptr;
}

bool Library::modifyBorrower(const string& id, const string& name,
	const string& department, int maxBorrowCount)
{
	Borrower* borrower = findBorrower(id);
	if (borrower == nullptr)
		return false;
	int currentLoans = 0;
	for (const LoanRecord& loan : m_loans)
		if (loan.borrowerId == id)
			++currentLoans;
	if (maxBorrowCount < currentLoans)
		return false;
	return borrower->updateInfo(name, department, maxBorrowCount);
}

void Library::displayBorrower(const string& id) const//找借阅人信息
{
	Borrower* borrower = findBorrower(id);
	if (borrower == nullptr)
	{
		cout << "未找到该借阅人。" << endl;
		return;
	}
	int borrowedCount = 0;
	for (const LoanRecord& loan : m_loans)
		if (loan.borrowerId == id)
			++borrowedCount;
	cout << "类型：" << borrower->getType() << '\n'//getType()多态，输出借阅人信息,多态
		<< "编号：" << borrower->getId() << '\n'
		<< "姓名：" << borrower->getName() << '\n'
		<< "院系：" << borrower->getDepartment() << '\n'
		<< "借阅上限：" << borrower->getMaxBorrowCount() << '\n'
		<< "当前借阅：" << borrowedCount << endl;
}

void Library::displayBorrowedResources(const string& borrowerId) const//个人借阅清单
{
	Borrower* borrower = findBorrower(borrowerId);
	if (borrower == nullptr)
	{
		cout << "未找到该借阅人。" << endl;
		return;
	}
	vector<const Resource*> resources;
	for (const LoanRecord& loan : m_loans)
		if (loan.borrowerId == borrowerId)
			resources.push_back(loan.resource);
	borrower->displayBorrowedResources(resources);
}

bool Library::borrowResource(const string& borrowerId, const string& resourceId)//借阅资源
{
	Borrower* borrower = findBorrower(borrowerId);
	Resource* resource = findResource(resourceId);
	if (borrower == nullptr || resource == nullptr || m_loans.size() >= MAX_LOANS)//超过最大借阅记录限制
		return false;
	int currentLoans = 0;
	for (const LoanRecord& loan : m_loans)
	{
		if (loan.borrowerId == borrowerId && loan.resource == resource)
			return false;
		if (loan.borrowerId == borrowerId)
			++currentLoans;
	}//遍历 m_loans，统计当前借阅人已借资源数量，并检查是否已借过该资源
	if (currentLoans >= borrower->getMaxBorrowCount())
		return false;
	if (!resource->borrow())
		return false;
	m_loans.push_back({ borrowerId, resource });//往 vector 末尾加一条记录
	return true;
}

bool Library::returnResource(const string& borrowerId, const string& resourceId)//还书
{
	Resource* resource = findResource(resourceId);
	if (resource == nullptr)
		return false;
	for (auto loan = m_loans.begin(); loan != m_loans.end(); ++loan)
	{
		if (loan->borrowerId == borrowerId && loan->resource == resource)
		{
			if (!resource->returnResource())
				return false;
			m_loans.erase(loan);//删除 vector 中的借阅记录
			return true;
		}
	}
	return false;
}

void Library::runConsole(bool isAdministrator, const string& borrowerId)
{
	if (!isAdministrator && findBorrower(borrowerId) == nullptr)
	{
		cout << "未找到登录借阅人信息。" << endl;
		return;
	}

	while (true)
	{
		// 管理员可维护资源数量并安全删除无借阅关系的资源。
		if (isAdministrator)
			cout << endl << "===== 管理员图书管理 =====" << endl
				<< "1. 添加资源" << endl << "2. 查询资源" << endl
				<< "3. 查看所有资源" << endl << "4. 修改资源信息" << endl
				<< "5. 增加资源数量" << endl << "6. 减少资源数量" << endl
				<< "7. 删除资源" << endl
				<< "0. 返回" << endl;
		else
			cout << endl << "===== 用户借阅服务 =====" << endl
				<< "1. 查看所有资源" << endl << "2. 按编号查询资源" << endl
				<< "3. 借阅资源" << endl << "4. 归还资源" << endl
				<< "5. 查看我的资料" << endl << "6. 查看我的借阅" << endl
				<< "7. 修改我的资料" << endl
				<< "0. 退出登录" << endl;

		int choice = readInt("请选择操作：");
		if (choice == 0)
			return;

		if (isAdministrator)
		{
			switch (choice)
			{
			case 1:
			{
				cout << "资源类型：1.一般图书  2.杂志  3.电子资源" << endl;
				int type = readInt("请选择：");
				string id = readText("资源编号：");
				string title = readText("资源名称：");
				int quantity = readInt("数量：");
				unique_ptr<Resource> resource;
				if (type == 1)
				{
					string author = readText("作者：");
					string publisher = readText("出版社：");
					string isbn = readText("ISBN：");
					double price = 0;
					cout << "价格：";
					if (cin >> price)
					{
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
						int pages = readInt("页数：");
						if (price >= 0 && pages > 0)
							resource = make_unique<LibraryBook>(id, title, author, publisher, isbn, price, pages, quantity);
					}
					else
					{
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
					}
				}
				else if (type == 2)
				{
					string publisher = readText("出版社：");
					int issue = readInt("期号：");
					string date = readText("出版日期：");
					if (issue > 0)
						resource = make_unique<Magazine>(id, title, publisher, issue, date, quantity);
				}
				else if (type == 3)
				{
					string format = readText("资源格式：");
					string url = readText("访问地址：");
					resource = make_unique<ElectronicResource>(id, title, format, url, quantity);
				}
				if (resource && addResource(std::move(resource)))
					cout << "资源添加成功。" << endl;
				else
					cout << "添加失败：类型、数量或编号不符合要求。" << endl;
				break;
			}
			case 2: displayResource(readText("资源编号：")); break;
			case 3: displayAllResources(); break;//所有资源信息输出
			case 4:
			{
				string id = readText("资源编号：");
				Resource* resource = findResource(id);
				if (!resource)
				{
					cout << "未找到该资源。" << endl;
					break;
				}
				string title = readText("新名称：");
				int quantity = readInt("新总数量（不得小于已借数量）：");
				if (title.empty() || quantity < resource->getBorrowedCount())
				{
					cout << "修改失败：名称为空或数量小于已借数量。" << endl;
					break;
				}
				bool detailsUpdated = false;
				if (auto* book = dynamic_cast<LibraryBook*>(resource))
				{
					string author = readText("新作者：");
					string publisher = readText("新出版社：");
					string isbn = readText("新ISBN：");
					double price;
					cout << "新价格：";
					if (!(cin >> price))
					{
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
						break;
					}
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					detailsUpdated = book->updateDetails(author, publisher, isbn, price,
						readInt("新页数："));
				}
				else if (auto* magazine = dynamic_cast<Magazine*>(resource))
					detailsUpdated = magazine->updateDetails(readText("新出版社："),
						readInt("新期号："), readText("新出版日期："));
				else if (auto* electronic = dynamic_cast<ElectronicResource*>(resource))
					detailsUpdated = electronic->updateDetails(readText("新资源格式："),
						readText("新访问地址："));
				if (detailsUpdated && resource->updateCommonInfo(title, quantity))
					cout << "资源信息已修改。" << endl;
				else
					cout << "修改失败：资源信息无效。" << endl;
				break;
			}
			// 调整已有资源数量并显示更新后的总量。
			case 5:
			{
				string id = readText("资源编号：");
				Resource* resource = findResource(id);
				if (!resource)
				{
					cout << "未找到该资源。" << endl;
					break;
				}
				int count = readInt("增加数量：");
				if (resource->addQuantity(count))
					cout << "增加成功，当前总数量：" << resource->getQuantity() << endl;
				else
					cout << "增加失败：数量必须大于 0。" << endl;
				break;
			}
			case 6:
			{
				string id = readText("资源编号：");
				Resource* resource = findResource(id);
				if (!resource)
				{
					cout << "未找到该资源。" << endl;
					break;
				}
				int count = readInt("减少数量：");
				if (resource->reduceQuantity(count))
					cout << "减少成功，当前总数量：" << resource->getQuantity() << endl;
				else
					cout << "减少失败：数量必须大于 0，且减少后总数不能小于已借出数量。" << endl;
				break;
			}
			// 删除前展示资源并要求管理员确认。
			case 7:
			{
				string id = readText("资源编号：");
				Resource* resource = findResource(id);
				if (!resource)
				{
					cout << "删除失败：资源不存在或仍有未归还的借阅记录。" << endl;
					break;
				}
				resource->display();//display()的多态调用，输出资源的详细信息
				if (readText("确认删除？(y/n)：") != "y")
				{
					cout << "已取消删除。" << endl;
					break;
				}
				if (removeResource(id))
					cout << "资源已删除。" << endl;
				else
					cout << "删除失败：资源不存在或仍有未归还的借阅记录。" << endl;
				break;
			}
			default: cout << "无效选项。" << endl; break;
			}
			continue;
		}

		switch (choice)
		{
		case 1: displayAllResources(); break;//所有资源信息输出
		case 2: displayResource(readText("资源编号：")); break;
		case 3:
			if (borrowResource(borrowerId, readText("资源编号：")))
				cout << "借阅成功。" << endl;
			else
				cout << "借阅失败：请检查资源、库存、借阅上限或借阅记录。" << endl;
			break;
		case 4:
			if (returnResource(borrowerId, readText("资源编号：")))
				cout << "归还成功。" << endl;
			else
				cout << "归还失败：未找到对应借阅记录。" << endl;
			break;
		case 5: displayBorrower(borrowerId); break;
		case 6: displayBorrowedResources(borrowerId); break;
		case 7:
		{
			Borrower* borrower = findBorrower(borrowerId);
			if (!borrower)
				return;
			cout << "当前姓名：" << borrower->getName() << '\n'
				<< "当前院系：" << borrower->getDepartment() << '\n'
				<< "当前借阅上限：" << borrower->getMaxBorrowCount() << endl;
			if (modifyBorrower(borrowerId, readText("新姓名："), readText("新院系："),
				readInt("新最大借阅数量：")))
				cout << "个人资料已修改。" << endl;
			else
				cout << "修改失败：信息无效或最大借阅数低于当前借阅数。" << endl;
			break;
		}
		default: cout << "无效选项，请重新选择。" << endl; break;
		}
	}
}
