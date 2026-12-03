#pragma once

#include "Borrower.h"

class Student : public Borrower
{
public:
	Student(const std::string& id, const std::string& name, const std::string& department,
		int maxBorrowCount);

	std::string getType() const override;
	void save(std::ostream& output) const override;
};
