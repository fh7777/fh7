#include "Student.h"
#include <iomanip>
#include <ostream>

Student::Student(const std::string& id, const std::string& name,
	const std::string& department,
	int maxBorrowCount)
	: Borrower(id, name, department, maxBorrowCount)
{
}

std::string Student::getType() const
{
	return "学生";
}

void Student::save(std::ostream& output) const//虚函数
{
	output << "STUDENT " << std::quoted(Borrower::getId()) << ' '
		<< std::quoted(Borrower::getName()) << ' ' << std::quoted(getDepartment()) << ' '
		<< getMaxBorrowCount() << '\n';
}
