#include <string>

#ifndef ONLY_ONCE_ACCOUNT_H
#define ONLY_ONCE_ACCOUNT_H

using std::string;

const int NAME_LEN = 20;

//계좌 관리 위한 클래스 선언 > container 클래스
class Account {
	int id;
	int balance;
	string name;

public:
	Account(int _id = 0, int _balance = 0, string _name = " ")
	{
		id = _id;
		balance = _balance;
		name = _name;
	}

	~Account()
	{

	}

	void SetId(int id);
	void SetBalance(int blance);
	void SetName(string name);

	int GetId();
	int GetBalance();
	string GetName();
};

void Account::SetId(int _id)
{
	this->id = _id;
}

void Account::SetBalance(int _balance)
{
	this->balance = _balance;
}

void Account::SetName(string _name)
{
	this->name = _name;
}

int Account::GetId()
{
	return id;
}

int Account::GetBalance()
{
	return balance;
}

string Account::GetName()
{
	return name;
}

#endif