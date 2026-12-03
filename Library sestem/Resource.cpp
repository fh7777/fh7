#include "Resource.h"

Resource::Resource(const std::string& id, const std::string& title, int quantity)
	: m_id(id), m_title(title), m_quantity(quantity), m_borrowedCount(0)
{
}

const std::string& Resource::getId() const
{
	return m_id;
}

const std::string& Resource::getTitle() const
{
	return m_title;
}

int Resource::getQuantity() const
{
	return m_quantity;
}

int Resource::getAvailableQuantity() const
{
	return m_quantity - m_borrowedCount;
}

int Resource::getBorrowedCount() const
{
	return m_borrowedCount;
}

bool Resource::updateCommonInfo(const std::string& title, int quantity)
{
	if (title.empty() || quantity < m_borrowedCount)
		return false;
	m_title = title;
	m_quantity = quantity;
	return true;
}

bool Resource::addQuantity(int count)
{
	if (count <= 0)
		return false;
	m_quantity += count;
	return true;
}

bool Resource::reduceQuantity(int count)
{
	if (count <= 0 || count > getAvailableQuantity())
		return false;
	m_quantity -= count;
	return true;
}

bool Resource::borrow()
{
	if (getAvailableQuantity() <= 0)
		return false;
	++m_borrowedCount;
	return true;
}

bool Resource::returnResource()
{
	if (m_borrowedCount <= 0)
		return false;
	--m_borrowedCount;
	return true;
}
