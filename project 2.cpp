#include <iostream>
#include <string>
using namespace std;
struct statistics {
	int totalCustomers;
	int totalAccounts;
	double totalBalance;
	double totalDeposits;
	double totalWithdrawals;
};
class Customer {
private:
	string customerID;
	string name;
	string dateOfBirth;
	int phoneNumber;
	string address;
public:
	Customer(string customerID, string name, string dateOfBirth, int phoneNumber, string address) {
		this->customerID = customerID;
		this->name = name;
		this->dateOfBirth = dateOfBirth;
		this->phoneNumber = phoneNumber;
		this->address = address;
	}
	Customer() {
		customerID = "";
		name = "";
		dateOfBirth = "";
		phoneNumber = 0;
		address = "";
	}
	~Customer() {
		cout << "Destructor called for Customer ID: " << customerID << endl;
	}
	string getterCustomerID() {
		return customerID;
	}
	string getterName() {
		return name;
	}
	string getterDateOfBirth() {
		return dateOfBirth;
	}
	int getterPhoneNumber() {
		return phoneNumber;
	}
	string getterAddress() {
		return address;
	}
	void setterCustomerID(string customerID) {
		this->customerID = customerID;
	}
	void setterName(string name) {
		this->name = name;
	}
	void setterDateOfBirth(string dateOfBirth) {
		this->dateOfBirth = dateOfBirth;
	}
	void setterPhoneNumber(int phoneNumber) {
		this->phoneNumber = phoneNumber;
	}
	void setterAddress(string address) {
		this->address = address;
	}
	void displayCustomerInfo() {
		cout << "Customer ID: " << customerID << endl;
		cout << "Name: " << name << endl;
		cout << "Date of Birth: " << dateOfBirth << endl;
		cout << "Phone Number: " << phoneNumber << endl;
		cout << "Address: " << address << endl;
	}

};
class Account {
protected:
	string accountnumber;
	string customerID;
	string accountType;
	double balance;
	string status;
public:
	Account() {
		accountnumber = "";
		customerID = "";
		accountType = "";
		balance = 0.0;
		status = "";
	}
	Account(string accountnumber, string customerID, string accountType, double balance, string status) {
		this->accountnumber = accountnumber;
		this->customerID = customerID;
		this->accountType = accountType;
		this->balance = balance;
		this->status = status;
	}
	virtual ~Account() {
		cout << "Destructor called for Account Number: " << accountnumber << endl;
	}
	string getterAccountNumber() {
		return accountnumber;
	}
	string getterCustomerID() {
		return customerID;
	}
	string getterAccountType() {
		return accountType;
	}
	string getterStatus() {
		return status;
	}
	double getterBalance() {
		return balance;
	}
	void setterAccountNumber(string accountnumber) {
		this->accountnumber = accountnumber;
	}
	void setterCustomerID(string customerID) {
		this->customerID = customerID;
	}
	void setterAccountType(string accountType) {
		this->accountType = accountType;
	}
	void setterBalance(double balance) {
		this->balance = balance;
	}
	void setterStatus(string status) {
		this->status = status;
	}
	void closeAccount() {
		status = "Closed";
		cout << "Account " << accountnumber << " has been closed." << endl;
	}
	virtual void deposit(double amount) {
		if (status == "Closed") {
			throw string("Cannot deposit to a closed account.");
		}
		if (amount <= 0) {
			throw string("Deposit amount must be positive.");
		}
		balance += amount;
		cout << "Deposited: " << amount << ". New balance: " << balance << endl;
	}
	virtual void withdraw(double amount) {
		if (status == "Closed") {
			throw string("Cannot withdraw from a closed account.");
		}
		if (amount <= 0) {
			throw string("Withdrawal amount must be positive.");
		}
		if (amount > balance) {
			throw string("Insufficient funds for withdrawal.");
		}
		balance -= amount;
		cout << "Withdrew: " << amount << ". New balance: " << balance << endl;
	}
	void displayAccountInfo() {
		cout << "Account Number: " << accountnumber << endl;
		cout << "Customer ID: " << customerID << endl;
		cout << "Account Type: " << accountType << endl;
		cout << "Balance: " << balance << endl;
		cout << "Status: " << status << endl;
	}

};
class SavingsAccount : public Account {
private:
	double interestRate;
public:
	SavingsAccount(string accountnumber, string customerID, double balance, string status, double interestRate)
		: Account(accountnumber, customerID, "Savings", balance, status) {
		this->interestRate = interestRate;
	}
	~SavingsAccount() {
		cout << "Destructor called for Savings Account Number: " << accountnumber << endl;
	}
	double getterInterestRate() {
		return interestRate;
	}
	void setterInterestRate(double interestRate) {
		this->interestRate = interestRate;
	}
	void displayAccountInfo() {
		Account::displayAccountInfo();
		cout << "Interest Rate: " << interestRate << "%" << endl;
	}
};
class CheckingAccount : public Account {
private:
	double maxWithdrawalLimit;
public:
	CheckingAccount(string accountnumber, string customerID, double balance, string status, double maxWithdrawalLimit)
		: Account(accountnumber, customerID, "Checking", balance, status) {
		this->maxWithdrawalLimit = maxWithdrawalLimit;
	}
	~CheckingAccount() {
		cout << "Destructor called for Checking Account Number: " << accountnumber << endl;
	}
	double getterMaxWithdrawalLimit() {
		return maxWithdrawalLimit;
	}
	void setterMaxWithdrawalLimit(double maxWithdrawalLimit) {
		this->maxWithdrawalLimit = maxWithdrawalLimit;
	}
	void displayAccountInfo() {
		Account::displayAccountInfo();
		cout << "Maximum Withdrawal Limit: " << maxWithdrawalLimit << endl;
	}
	void withdraw(double amount) override {
		if (status == "Closed") {
			throw string("Cannot withdraw from a closed account.");
		}
		if (amount <= 0) {
			throw string("Withdrawal amount must be positive.");
		}
		if (amount > maxWithdrawalLimit) {
			throw string("Withdrawal amount exceeds the maximum withdrawal limit.");
		}
		Account::withdraw(amount);
	}
};
class Transaction {
private:
	string transactionID;
	string Type;
	string AccountNumber;
	double amount;
	string description;
public:
	Transaction(string transactionID, string Type, string AccountNumber, double amount, string description) {
		this->transactionID = transactionID;
		this->Type = Type;
		this->AccountNumber = AccountNumber;
		this->amount = amount;
		this->description = description;
	}
	Transaction() {
		transactionID = "";
		Type = "";
		AccountNumber = "";
		amount = 0.0;
		description = "";
	}
	~Transaction() {
		cout << "Destructor called for Transaction ID: " << transactionID << endl;
	}
	string getterTransactionID() {
		return transactionID;
	}
	string getterType() {
		return Type;
	}
	string getterAccountNumber() {
		return AccountNumber;
	}
	double getterAmount() {
		return amount;
	}
	string getterDescription() {
		return description;
	}
	void setterTransactionID(string transactionID) {
		this->transactionID = transactionID;
	}
	void setterType(string Type) {
		this->Type = Type;
	}
	void setterAccountNumber(string AccountNumber) {
		this->AccountNumber = AccountNumber;
	}
	void setterAmount(double amount) {
		this->amount = amount;
	}
	void setterDescription(string description) {
		this->description = description;
	}
	void displayTransactionInfo() {
		cout << "Transaction ID: " << transactionID << endl;
		cout << "Type: " << Type << endl;
		cout << "Account Number: " << AccountNumber << endl;
		cout << "Amount: " << amount << endl;
		cout << "Description: " << description << endl;
	}
};
class Bank {
private:
	Customer customers[100];
	int customerCount;
	Account* accounts[200];
	int accountCount;
	Transaction transactions[500];
	int transactionCount;
public:
	int findCustomerId(string customerID) {
		for (int i = 0; i < customerCount; i++) {
			if (customers[i].getterCustomerID() == customerID) {
				return i;
			}
		}
		return -1;
	}
	Account* findAccountNumber(string accountNumber) {
		for (int i = 0; i < accountCount; i++) {
			if (accounts[i]->getterAccountNumber() == accountNumber) {
				return accounts[i];
			}
		}
		return NULL;
	}
	void saveTransaction(string Type, string AccountNumber, double amount, string description) {
		if (transactionCount > 500) {
			cout << "Transaction limit reached. Cannot save more transactions." << endl;
			return;
		}
		string transactionID = "TXN" + to_string(transactionCount + 1);
		transactions[transactionCount] = Transaction(transactionID, Type, AccountNumber, amount, description);
		transactionCount ++ ;
	}
	Bank() {
		customerCount = 0;
		accountCount = 0;
		transactionCount = 0;
	}
	~Bank() {
		for (int i = 0; i < accountCount; i++) {
			delete accounts[i];
		}
		cout << "Destructor called for Bank." << endl;
	}
	void addCustomer(string id,string name,string dateOfBirth,int phone,string address) {
		if (customerCount > 100) {
			throw string("Customer list is full");
		}
		if (findCustomerId(id) != -1) {
			throw string("Customer with ID ") + id + string(" already exists.");
		}
		customers[customerCount] = Customer(id, name, dateOfBirth, phone, address);
		customerCount++;
	}
	void displaycustomers() {
		if (customerCount <= 0) {
			cout << "No customers in the system." << endl;
			return;
		}
		cout << "=====================CUSTOMERS=====================" << endl;
		for (int i = 0; i < customerCount; i++) {
			customers[i].displayCustomerInfo();
		}
	}
	void searchCustomer(string customerID) {
		int index = findCustomerId(customerID);
		if (index == -1) {
			cout << "Customer with ID " << customerID << " not found." << endl;
			return;
		}
		customers[index].displayCustomerInfo();
	}
	void updateCustomer(string customerID, string name, string dateOfBirth, int phoneNumber, string address) {
		int index = findCustomerId(customerID);
		if (index == -1) {
			cout << "Customer with ID " << customerID << " not found." << endl;
			return;
		}
		customers[index].setterName(name);
		customers[index].setterDateOfBirth(dateOfBirth);
		customers[index].setterPhoneNumber(phoneNumber);
		customers[index].setterAddress(address);
		cout << "Customer information updated successfully." << endl;
	}	
	void deleteCustomer(string customerID) {
		int index = findCustomerId(customerID);
		if (index == -1) {
			cout << "Customer with ID " << customerID << " not found." << endl;
			return;
		}
		for (int i = 0; i < accountCount; i++) {
			if (accounts[i]->getterCustomerID() == customerID && accounts[i]->getterAccountType() == "Active") {
				cout << "Cannot delete customer with ID " << customerID << " because they have associated active accounts." << endl;
				return;
			}
		}
		for (int i = index; i < customerCount - 1; i++) {
			customers[i] = customers[i + 1];
		}
		customerCount--;
		cout << "Customer with ID " << customerID << " deleted successfully." << endl;
	}
	//quản lý tài khoản
	void openSavingsAccount(string accountnumber, string customerid, double balance, double rate) {
		if (accountCount > 200) {
			throw string("Account list is full");
		}
		if (findCustomerId(customerid) == -1) {
			throw string("Customer with ID ") + customerid + string(" does not exist.");
		}
		if (findAccountNumber(accountnumber) != NULL) {
			throw string("Account with number ") + accountnumber + string(" already exists.");
		}
		if (balance < 0 || rate < 0) {
			throw string("Balance must be positive and interest rate cannot be negative.");
		}
		accounts[accountCount] = new SavingsAccount(accountnumber, customerid, balance, "Active", rate);
		accountCount++;
		cout << "Savings account opened successfully." << endl;
	}
	void openCheckingAccount(string accountnumber, string customerid, double balance, double maxWithdrawalLimit) {
		if (accountCount > 200) {
			throw string("Account list is full");
		}
		if (findCustomerId(customerid) == -1) {
			throw string("Customer with ID ") + customerid + string(" does not exist.");
		}
		if (findAccountNumber(accountnumber) != NULL) {
			throw string("Account with number ") + accountnumber + string(" already exists.");
		}
		if (balance < 0 || maxWithdrawalLimit <= 0) {
			throw string("Balance and maximum withdrawal limit must be positive.");
		}
		accounts[accountCount] = new CheckingAccount(accountnumber, customerid, balance, "Active", maxWithdrawalLimit);
		accountCount++;
		cout << "Checking account opened successfully." << endl;
	}
	void displayallaccounts() {
		if (accountCount <= 0) {
			cout << "No accounts in the system." << endl;
			return;
		}
		cout << "=====================ACCOUNTS=====================" << endl;
		for (int i = 0; i < accountCount; i++) {
			accounts[i]->displayAccountInfo();
		}
	}
	void searchAccount(string accountNumber) {
		Account* account = findAccountNumber(accountNumber);
		if (account == NULL) {
			cout << "Account with number " << accountNumber << " not found." << endl;
			return;
		}
		account->displayAccountInfo();
	}
	void checkAccountdetails(string accountNumber) {
		Account* account = findAccountNumber(accountNumber);
		if (account == NULL) {
			cout << "Account with number " << accountNumber << " not found." << endl;
			return;
		}
		cout << "=====================ACCOUNT DETAILS=====================" << endl;
		account->displayAccountInfo();
		int index = findCustomerId(account->getterCustomerID());
		if (index != -1) {
			cout << "Owner Information:" << endl;
			customers[index].displayCustomerInfo();
		}
	}
	void closeaccount(string accountNumber) {
		Account* account = findAccountNumber(accountNumber);
		if (account == NULL) {
			cout << "Account with number " << accountNumber << " not found." << endl;
			return;
		}
		account->closeAccount();
	}
	void deposit(string accountNumber, double amount) {
		Account* account = findAccountNumber(accountNumber);
		if (account == NULL) {
			cout << "Account with number " << accountNumber << " not found." << endl;
			return;
		}
		try {
			account->deposit(amount);
			saveTransaction("Deposit", accountNumber, amount, "Deposit to account");
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
	void withdraw(string accountNumber, double amount) {
		Account* account = findAccountNumber(accountNumber);
		if (account == NULL) {
			cout << "Account with number " << accountNumber << " not found." << endl;
			return;
		}
		try {
			account->withdraw(amount);
			saveTransaction("Withdrawal", accountNumber, amount, "Withdrawal from account");
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
	void transfer(string fromAccountNumber, string toAccountNumber, double amount) {
		Account* fromAccount = findAccountNumber(fromAccountNumber);
		Account* toAccount = findAccountNumber(toAccountNumber);
		if (fromAccount == NULL || toAccount == NULL) {
			cout << "One or both accounts not found." << endl;
			return;
		}
		if (fromAccountNumber == toAccountNumber) {
			throw string("Cannot transfer to the same account.");
		}
		if (fromAccount->getterStatus() == "Closed" || toAccount->getterStatus() == "Closed") {
			throw string("Cannot transfer from/to a closed account.");
		}
		if (amount <= 0) {
			throw string("Transfer amount must be positive.");
		}
		try {
			fromAccount->withdraw(amount);
			toAccount->deposit(amount);
			saveTransaction("Transfer", fromAccountNumber, amount, "Transfer to account " + toAccountNumber);
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
	//Quản lý giao dịch
	//hiển thị giao dịch
	void displayalltransactions() {
		if (transactionCount <= 0) {
			cout << "No transactions in the system." << endl;
			return;
		}
		cout << "=====================TRANSACTIONS=====================" << endl;
		for (int i = 0; i < transactionCount; i++) {
			transactions[i].displayTransactionInfo();
		}
	}
	void searchTransaction(string id) {
		for (int i = 0;i < transactionCount;i++) {
			if (transactions[i].getterTransactionID() == id) {
				transactions[i].displayTransactionInfo();
				return;
			}
		}
		throw string("transaction with ID " + id + " not found.");
	}
	void displayAccounttransactions(string accountnumbers) {
		if (findAccountNumber(accountnumbers) == NULL) {
			throw string("Account with number " + accountnumbers + " not found.");
		}
		cout << "\n TRANSACTIONS HISTORY OF " << accountnumbers << endl;
		for (int i = 0;i < transactionCount;i++) {
			if (transactions[i].getterAccountNumber() == accountnumbers) {
				transactions[i].displayTransactionInfo();
			}
		}
	}
	//thống kê hệ thống
	statistics getstatistics() {
		statistics stats;
		stats.totalCustomers = customerCount;
		stats.totalAccounts = accountCount;
		stats.totalBalance = 0.0;
		stats.totalDeposits = 0.0;
		stats.totalWithdrawals = 0.0;
		for (int i = 0; i < accountCount; i++) {
			stats.totalBalance += accounts[i]->getterBalance();
		}
		for (int i = 0; i < transactionCount; i++) {
			if (transactions[i].getterType() == "Deposit") {
				stats.totalDeposits += transactions[i].getterAmount();
			}
			else if (transactions[i].getterType() == "Withdrawal") {
				stats.totalWithdrawals += transactions[i].getterAmount();
			}
		}
		return stats;

	}
};
//menu con
void menuCustomer(Bank& bank) {
	int choice=-1;
	while (choice != 0) {
		cout << "\n =====================CUSTOMER MANAGEMENT=====================" << endl;
		cout << "1.add customer" << endl;
		cout << "2.display all customers" << endl;
		cout << "3.search customer by ID" << endl;
		cout << "4.update customer" << endl;
		cout << "5.delete customer" << endl;
		cout << "0.Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();
		try {
			switch (choice) {
			case 1: {
				string id, name, dateOfBirth, address;
				int phone;
				cout << "Enter customer ID: ";getline(cin, id);
				cout << "Enter customer name: ";getline(cin, name);
				cout << "Enter customer date of birth: ";getline(cin, dateOfBirth);
				cout << "Enter customer address: ";getline(cin, address);
				cout << "Enter customer phone: ";cin >> phone;
				cin.ignore();
				bank.addCustomer(id, name, dateOfBirth, phone, address);
				cout << "Customer added successfully." << endl;
				break;
				}
			case 2:
				bank.displaycustomers();
				break;
			case 3: {
				string id;
				cout << "enter customer ID to search: ";getline(cin, id);
				bank.searchCustomer(id);
				break;
			}
			case 4: {
				string id, name, dateOfBirth, address;
				int phone;
				cout << "Enter customer ID to update: ";getline(cin, id);
				bank.searchCustomer(id);
				cout << "Enter customer new name: ";getline(cin, name);
				cout << "Enter customer new date of birth: ";getline(cin, dateOfBirth);
				cout << "Enter customer new address: ";getline(cin, address);
				cout << "Enter customer new phone: ";cin >> phone;
				cin.ignore();
				bank.updateCustomer(id, name, dateOfBirth, phone, address);
				cout << "Customer updated successfully." << endl;
				break;
			}
			case 5: {
				string id;
				cout << "enter customer ID to search: ";getline(cin, id);
				bank.deleteCustomer(id);
				break;
			}
			case 0:
				cout << "Exiting customer management." << endl;
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
}
void menuAccount(Bank& bank) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n =====================ACCOUNT MANAGEMENT=====================" << endl;
		cout << "1.open new account" << endl;
		cout << "2.display all accounts" << endl;
		cout << "3.search account by number" << endl;
		cout << "4.check account details" << endl;
		cout << "5.close account" << endl;
		cout << "0.Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();
		try {
			switch (choice) {
			case 1: {
				string accountnumber, customerid, type;
				double balance;
				cout << "Enter account number: ";getline(cin, accountnumber);
				cout << "Enter customer ID: ";getline(cin, customerid);
				cout << "Enter account type: ";getline(cin, type);
				cout << "Enter initial balance: ";cin >> balance;
				cin.ignore();
				if (type == "Savings") {
					double rate;
					cout << "Enter interest rate: ";cin >> rate;
					cin.ignore();
					bank.openSavingsAccount(accountnumber, customerid, balance, rate);
				}
				else if (type == "Checking") {
					double maxWithdrawalLimit;
					cout << "Enter maximum withdrawal limit: ";cin >> maxWithdrawalLimit;
					cin.ignore();
					bank.openCheckingAccount(accountnumber, customerid, balance, maxWithdrawalLimit);
				}
				else {
					cout << "Invalid account type. Please enter 'Savings' or 'Checking'." << endl;
				}
				break;
			}
			case 2:
				bank.displayallaccounts();
				break;
			case 3: {
				string accountnumber;
				cout << "Enter account number to search: ";getline(cin, accountnumber);
				bank.searchAccount(accountnumber);
				break;
			}
			case 4: {
				string accountnumber;
				cout << "Enter account number to search: ";getline(cin, accountnumber);
				bank.checkAccountdetails(accountnumber);
				break;
			}
			case 5: {
				string accountnumber;
				cout << "Enter account number to search: ";getline(cin, accountnumber);
				bank.closeaccount(accountnumber);
				break;
			}
			case 0:
				cout << "Exiting account management." << endl;
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
}
void menudeposit(Bank& bank) {
	int choice = -1;
	while (choice != 0) {
		cout<<"\n =====================DEPOSIT MANAGEMENT=====================" << endl;
		cout << "1. Deposit money" << endl;
		cout << "0. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();
		try {
			switch (choice) {
			case 1: {
				string accountnumber;
				double amount;
				cout << "Enter account number: ";getline(cin, accountnumber);
				cout << "Enter deposit amount: ";cin >> amount;
				cin.ignore();
				bank.deposit(accountnumber, amount);
				cout << "deposit successful." << endl;
				break;
			}
			case 0:
				cout << "Exiting deposit management." << endl;
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
}
void menuwithdraw(Bank& bank) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n =====================WITHDRAW MANAGEMENT=====================" << endl;
		cout << "1. Withdraw money" << endl;
		cout << "0. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();
		try {
			switch (choice) {
			case 1: {
				string accountnumber;
				double amount;
				cout << "Enter account number: ";getline(cin, accountnumber);
				cout << "Enter withdrawal amount: ";cin >> amount;
				cin.ignore();
				bank.withdraw(accountnumber, amount);
				cout << "withdraw successful." << endl;
				break;
			}
			case 0:
				cout << "Exiting withdraw management." << endl;
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
}
void menutransfer(Bank& bank) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n =====================TRANSFER MANAGEMENT=====================" << endl;
		cout << "1. Transfer money" << endl;
		cout << "0. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();
		try {
			switch (choice) {
			case 1: {
				string fromAccountNumber, toAccountNumber;
				double amount;
				cout << "Enter source account number: ";getline(cin, fromAccountNumber);
				cout << "Enter destination account number: ";getline(cin, toAccountNumber);
				cout << "Enter transfer amount: ";cin >> amount;
				cin.ignore();
				bank.transfer(fromAccountNumber, toAccountNumber, amount);
				cout << "transfer successful." << endl;
				break;
			}
			case 0:
				cout << "Exiting transfer management." << endl;
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}

}
void menutransactions(Bank& bank) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n =====================TRANSACTION MANAGEMENT=====================" << endl;
		cout << "1. Display all transactions" << endl;
		cout << "2. Search transaction by ID" << endl;
		cout << "3. Display transactions of an account" << endl;
		cout << "0. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();
		try {
			switch (choice) {
			case 1:
				bank.displayalltransactions();
				break;
			case 2: {
				string transactionID;
				cout << "Enter transaction ID to search: ";getline(cin, transactionID);
				bank.searchTransaction(transactionID);
				break;
			}
			case 3: {
				string accountNumber;
				cout << "Enter account number to display transactions: ";getline(cin, accountNumber);
				bank.displayAccounttransactions(accountNumber);
				break;
			}
			case 0:
				cout << "Exiting transaction management." << endl;
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
}
void menustatistics(Bank& bank) {
	statistics stats = bank.getstatistics();
	cout << "\n =====================STATISTICS=====================" << endl;
	cout << "Total Customers: " << stats.totalCustomers << endl;
	cout << "Total Accounts: " << stats.totalAccounts << endl;
	cout << "Total Balance: " << stats.totalBalance << endl;
	cout << "Total Deposits: " << stats.totalDeposits << endl;
	cout << "Total Withdrawals: " << stats.totalWithdrawals << endl;
}

int main() {
	Bank bank;
	int choice = -1;
	while (choice != 0) {
		cout << "\n =====================BANK MANAGEMENT SYSTEM=====================" << endl;
		cout << "1. Customer Management" << endl;
		cout << "2. Account Management" << endl;
		cout << "3. Deposit Management" << endl;
		cout << "4. Withdraw Management" << endl;
		cout << "5. Transfer Management" << endl;
		cout << "6. Transaction Management" << endl;
		cout << "7. Statistics" << endl;
		cout << "0. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore();
		try {
			switch (choice) {
			case 1:
				menuCustomer(bank);
				break;
			case 2:
				menuAccount(bank);
				break;
			case 3:
				menudeposit(bank);
				break;
			case 4:
				menuwithdraw(bank);
				break;
			case 5:
				menutransfer(bank);
				break;
			case 6:
				menutransactions(bank);
				break;
			case 7:
				menustatistics(bank);
				break;
			case 0:
				cout << "Exiting the program." << endl;
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		}
		catch (string& errorMessage) {
			cout << "Error: " << errorMessage << endl;
		}
	}
	return 0;
}
