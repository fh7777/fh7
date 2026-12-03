#pragma once

#include "Borrower.h"

class Teacher : public Borrower
{
public:
	Teacher(const std::string& id, const std::string& name,
		const std::string& department, int maxBorrowCount);

	std::string getType() const override;
	void save(std::ostream& output) const override;
};
