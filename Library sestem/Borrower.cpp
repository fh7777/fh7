#include "Borrower.h"
#include "Resource.h"
#include <iostream>

Borrower::Borrower(const std::string& id, const std::string& name,
	const std::string& department, int maxBorrowCount)
	: m_id(id), m_name(name), m_department(department), m_maxBorrowCount(maxBorrowCount)
{
}

const std::string& Borrower::getId() const
{
	return m_id;
}

const std::string& Borrower::getName() const
{
	return m_name;
}

const std::string& Borrower::getDepartment() const
{
	return m_department;
}

int Borrower::getMaxBorrowCount() const
{
	return m_maxBorrowCount;
}

bool Borrower::updateInfo(const std::string& name, const std::string& department,
	int maxBorrowCount)
{
	if (name.empty() || maxBorrowCount <= 0)
		return false;
	m_name = name;
	m_department = department;
	m_maxBorrowCount = maxBorrowCount;
	return true;
}

void Borrower::displayBorrowedResources(const std::vector<const Resource*>& resources) const//打印个人借阅记录
{
	if (resources.empty())
	{
		std::cout << "当前没有借阅资源。" << std::endl;
		return;
	}
	std::cout << "借阅人：" << m_name << "（" << m_id << "）" << std::endl;
	for (const Resource* resource : resources)
	{
		std::cout << "------------------------------" << std::endl;
		resource->display();//display()的多态调用，输出资源的详细信息
	}
}//依赖resource：借阅人只是拿着资源指针看一下 调用虚函数
