#pragma once

#include "Resource.h"

class Magazine : public Resource
{
private:
	std::string m_publisher;
	int m_issueNumber;
	std::string m_publishDate;

public:
	Magazine(const std::string& id, const std::string& title,
		const std::string& publisher, int issueNumber,
		const std::string& publishDate, int quantity);

	std::string getType() const override;
	void display() const override;
	void save(std::ostream& output) const override;
	bool updateDetails(const std::string& publisher, int issueNumber,
		const std::string& publishDate);
};
