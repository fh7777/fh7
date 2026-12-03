#pragma once

#include "Resource.h"

class ElectronicResource : public Resource
{
private:
	std::string m_format;
	std::string m_url;

public:
	ElectronicResource(const std::string& id, const std::string& title,
		const std::string& format, const std::string& url, int quantity);

	std::string getType() const override;
	void display() const override;
	void save(std::ostream& output) const override;
	bool updateDetails(const std::string& format, const std::string& url);
};
