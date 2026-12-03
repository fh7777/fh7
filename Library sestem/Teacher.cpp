#include "Teacher.h"
#include <iomanip>
#include <ostream>

Teacher::Teacher(const std::string& id, const std::string& name,
	const std::string& department, int maxBorrowCount)
	: Borrower(id, name, department, maxBorrowCount)
{
}

std::string Teacher::getType() const
{
	return "教师";
}

void Teacher::save(std::ostream& output) const
{
	output << "TEACHER " << std::quoted(getId()) << ' '
		<< std::quoted(getName()) << ' ' << std::quoted(getDepartment()) << ' '
		<< getMaxBorrowCount() << '\n';
}
