#pragma once

#include "Borrower.h"
#include "Resource.h"
#include <memory>
#include <string>
#include <vector>

class Library
{
private:
	struct LoanRecord
	{
		std::string borrowerId;
		Resource* resource;
	};
 

	static const int MAX_BORROWERS = 1000;
	static const int MAX_LOANS = 5000;
	std::vector<std::unique_ptr<Resource>> m_resources;//组合 Library 用三个 vector 独占管理三类数据。
	std::vector<std::unique_ptr<Borrower>> m_borrowers;
	std::vector<LoanRecord> m_loans;//所有借阅记录

	bool m_loadFailed = false; 

	void loadData();
	void saveData() const;
	bool addResource(std::unique_ptr<Resource> resource);
	Resource* findResource(const std::string& id) const;

public:
	Library();
	~Library();

	void displayResource(const std::string& id) const;
	void displayAllResources() const;

	bool removeResource(const std::string& id);

	bool addBorrower(std::unique_ptr<Borrower> borrower);

	bool removeBorrower(const std::string& id);
	Borrower* findBorrower(const std::string& id) const;
	bool modifyBorrower(const std::string& id, const std::string& name,
		const std::string& department, int maxBorrowCount);
	void displayBorrower(const std::string& id) const;
	void displayBorrowedResources(const std::string& borrowerId) const;
	bool borrowResource(const std::string& borrowerId, const std::string& resourceId);
	bool returnResource(const std::string& borrowerId, const std::string& resourceId);
	void runConsole(bool isAdministrator, const std::string& borrowerId = "");
};
