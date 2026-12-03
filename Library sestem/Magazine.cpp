#include "Magazine.h"
#include <iomanip>
#include <iostream>

Magazine::Magazine(const std::string& id, const std::string& title,
	const std::string& publisher, int issueNumber,
	const std::string& publishDate, int quantity)
	: Resource(id, title, quantity), m_publisher(publisher),
	  m_issueNumber(issueNumber), m_publishDate(publishDate)
{
}

std::string Magazine::getType() const
{
	return "杂志";
}

void Magazine::display() const
{
	std::cout << "类型：" << getType() << '\n'
		<< "编号：" << getId() << '\n'
		<< "刊名：" << getTitle() << '\n'
		<< "出版社：" << m_publisher << '\n'
		<< "期号：" << m_issueNumber << '\n'
		<< "出版日期：" << m_publishDate << '\n'
		<< "总数量：" << getQuantity() << '\n'
		<< "可借数量：" << getAvailableQuantity() << '\n';
}

void Magazine::save(std::ostream& output) const
{
	output << "MAGAZINE " << std::quoted(getId()) << ' '
		<< std::quoted(getTitle()) << ' ' << getQuantity() << ' '
		<< std::quoted(m_publisher) << ' ' << m_issueNumber << ' '
		<< std::quoted(m_publishDate) << '\n';
}

bool Magazine::updateDetails(const std::string& publisher, int issueNumber,
	const std::string& publishDate)
{
	if (publisher.empty() || issueNumber <= 0 || publishDate.empty())
		return false;
	m_publisher = publisher;
	m_issueNumber = issueNumber;
	m_publishDate = publishDate;
	return true;
}
