#include<iostream>
#include<string>
using namespace std;

class Account
{
private:
	int accountNumber;
	string name;
	double balance;
	int pin;

public:
	Account()
	{
		accountNumber = 0;
		name = "";
		balance = 0.0;
		pin = 0;
	}
	Account(int accNum, string n, double b, int p)
	{
		accountNumber = accNum;
		name = n;
		balance = b;
		pin = p;
	}

	// setters & getters
	void setAccountNumber(int accNum)
	{
		accountNumber = accNum;
	}
	void setName(string n)
	{
		name = n;
	}
	void setBalance(double b)
	{
		balance = b;
	}
	void setPin(int p)
	{
		pin = p;
	}
	int getAccountNumber()
	{
		return accountNumber;
	}
	string getName()
	{
		return name;
	}
	double getBalance()
	{
		return balance;
	}
	int getPin()
	{
		return pin;
	}

	// functions
	bool login(int accNum, int p)
	{
		return (accountNumber == accNum && pin == p);
	}

	void deposit(double amount)
	{
		if (amount > 0)
		{
			balance += amount;
			cout << "Deposit successful! New balance: " << balance << endl;
		}
	}

	void withdraw(double amount)
	{
		if (amount > 0 && amount <= balance)
		{
			balance -= amount;
			cout << "Withdrawal successful! New balance: " << balance << endl;
		}
		else
		{
			cout << "Insufficient balance!" << endl;
		}
	}
	void receive(double amount)
	{
		balance += amount;
	}

	void transfer(Account* toAcc, double amount)
	{
		if (amount <= 0 || amount > balance)
		{
			cout << "Insufficient balance!" << endl;
			return;
		}

		balance -= amount;
		toAcc->receive(amount);
		cout << "Transfer Done successfully...." << endl;
	}

	void showInfo()
	{
		cout << "Account Number: " << accountNumber << endl;
		cout << "Name: " << name << endl;
		cout << "Balance: " << balance << endl;
	}

};

class Bank
{
private:
	Account accounts[100];
	int count;

public:
	Bank()
	{
		count = 0;
	}

	void createAccount(int accNum, string n, double b, int p)
	{
		if (count < 100)
		{
			accounts[count] = Account(accNum, n, b, p);
			count++;
		}
		else
		{
			cout << "Bank is full!\n";
		}
	}

	Account* findAccount(int accNum)
	{
		for (int i = 0; i < count; i++)
		{
			if (accounts[i].getAccountNumber() == accNum)
			{
				return &accounts[i];
			}
		}
		return nullptr;
	}
};

int main()
{
	Bank bank;
	int choice;

	while (true)
	{
		cout << "\n------Bank System------\n";
		cout << "1. Create Account\n";
		cout << "2. Login\n";
		cout << "3. Exit\n";
		cout << "Enter your choice: ";
		cin >> choice;


		if (choice == 1)
		{
			int accNum, pin;
			string name;
			double balance;

			cout << "Enter Account Number: ";
			cin >> accNum;

			cout << "Enter Name: ";
			cin >> name;

			cout << "Enter Balance: ";
			cin >> balance;

			cout << "Enter PIN: ";
			cin >> pin;

			bank.createAccount(accNum, name, balance, pin);
			cout << "Account created successfully\n";
		}

		else if (choice == 2)
		{
			int accNum, pin;

			cout << "Enter Account Number: ";
			cin >> accNum;

			cout << "Enter PIN: ";
			cin >> pin;

			Account* user = bank.findAccount(accNum);

			if (user != nullptr && user->login(accNum, pin)) 
			{
				cout << "Login Successful, Welcome " << user->getName() << "\n";
				int op;
				do
				{
					cout << "\n1. Deposit\n2. Withdraw\n3. Transfer\n4. Show Info\n5. Logout\n";
					cout << "Enter choice: ";
					cin >> op;

					if (op == 1)
					{
						double amount;
						cout << "Enter amount: ";
						cin >> amount;
						user->deposit(amount);
					}

					else if (op == 2)
					{
						double amount;
						cout << "Enter amount: ";
						cin >> amount;
						user->withdraw(amount);
					}

					else if (op == 3)
					{
						int toAcc;

						cout << "Enter receiver account: ";
						cin >> toAcc;

						Account* receiver = bank.findAccount(toAcc);

						if (receiver == nullptr)
						{
							cout << "Account not found!\n";
						}
						else
						{
							double amount;
							cout << "Enter amount: ";
							cin >> amount;
							user->transfer(receiver, amount);
						}
					}

					else if (op == 4)
					{
						user->showInfo();
					}

				} 
				while (op != 5);
			}
			else
			{
				cout << "Account not found or Wrong PIN\n";
			}
		}

		else if (choice == 3)
		{
			cout << "Goodbye\n";
			break;
		}

		else
		{
			cout << "Invalid choice\n";
		}
	}

	return 0;
}