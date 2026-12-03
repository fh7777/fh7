#include "ElectronicResource.h"
#include <iomanip>
#include <iostream>

ElectronicResource::ElectronicResource(const std::string& id,
	const std::string& title, const std::string& format,
	const std::string& url, int quantity)
	: Resource(id, title, quantity), m_format(format), m_url(url)
{
}

std::string ElectronicResource::getType() const//虚函数getType()的实现，返回资源类型
{
	return "电子资源";
}

void ElectronicResource::display() const
{
	std::cout << "类型：" << getType() << '\n'
		<< "编号：" << getId() << '\n'
		<< "资源名称：" << getTitle() << '\n'
		<< "格式：" << m_format << '\n'
		<< "访问地址：" << m_url << '\n'
		<< "总数量：" << getQuantity() << '\n'
		<< "可借数量：" << getAvailableQuantity() << '\n';
}

void ElectronicResource::save(std::ostream& output) const
{
	output << "ELECTRONIC " << std::quoted(getId()) << ' '
		<< std::quoted(getTitle()) << ' ' << getQuantity() << ' '
		<< std::quoted(m_format) << ' ' << std::quoted(m_url) << '\n';
}

bool ElectronicResource::updateDetails(const std::string& format, const std::string& url)
{
	if (format.empty() || url.empty())
		return false;
	m_format = format;
	m_url = url;
	return true;
}
