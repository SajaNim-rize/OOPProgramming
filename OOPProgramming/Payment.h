#include "Account.h"
#include<string>
#include<iostream>
#include<regex>

#ifndef ONLY_ONCE_PAYMENT_H
#define ONLY_ONCE_PAYMENT_H

using std::cout;
using std::cin;
using std::endl;
using std::string;


//실질적 로직 위한 클래스 선언 > control 클래스
class Payment {
private:
	Account* acnt;

protected:
	int index;

public:
	Payment(int _index = 0);
	~Payment();

	void PrintMenu();	//메뉴 출력

	Account* GetAcnt();
	int GetIndex();
	void SetIndex(int index);
	bool HasId(Account* _acnt, int _id);

	void MakeAccount(Account* _acnt);	//계좌 개설
	void Deposit(Account* _acnt);		//입금
	void WithDraw(Account* _acnt);	//출금
	void Inquire(Account* _acnt);		//잔액 조회
};

enum { MAKE = 1, DEPOSIT, WITHDRAW, INQUIRE, EXIT };

using std::regex;
using std::to_string;

const char* pattern = "^[1-9][0-9]*$";


//메뉴 출력 위한 함수로 수정 필요x
void Payment::PrintMenu()
{
	cout << endl;
	cout << "------Menu------" << endl;
	cout << " 1. 계좌 개설 " << endl;
	cout << " 2. 입금 " << endl;
	cout << " 3. 출금 " << endl;
	cout << " 4. 잔액 조회" << endl;
	cout << " 5. 프로그램 종료 " << endl;
	cout << endl;
}

Payment::Payment(int _index)
{
	index = _index;
	acnt = new Account;
}

Payment::~Payment()
{
	delete acnt;
}

Account* Payment::GetAcnt()
{
	return acnt;
}

//몇 개의 계좌가 있는지 확인할 때 사용
int Payment::GetIndex()
{
	return index;
}

void Payment::SetIndex(int _index)
{
	index = _index;
}

//사용자가 입력한 id값을 가지고 있는지 판단할 때 사용
bool Payment::HasId(Account* _acnt, int _id)
{
	if (_acnt->GetId() == _id)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool IsPositiveInt(string input) {
	std::regex pattern(R"(^[1-9][0-9]*$)");

	if (std::regex_match(input, pattern)) {
		return true;
	}
	else {
		return false;
	}
}


//계좌 생성 위한 함수
//조건 1. ID는 중복되지 아니한다.
void Payment::MakeAccount(Account* _acnt)
{
	int id;
	char* tName = new char[NAME_LEN];
	int balance;

	cout << endl;
	cout << " 계좌 개설 ------" << endl;
	cout << " 계좌  ID : ";		cin >> id;

	//여기서부터 
	//기존에 ID가 존재한다면
	try {
		if (!IsPositiveInt(to_string(id)))
		{
			//ErrorCode 0 : id 형식이 양의 정수가 아님
			throw 0;
		}
		if (HasId(_acnt, id))
		{
			//ErrorCode 1 : 이미 존재하는 ID를 생성하려 함
			throw 1;
		}
	}
	catch (int ex) {
		if (ex == 0)
		{
			cout << " ID의 형식이 잘못되었습니다. ... " << endl;
			return;
		}
		if (ex == 1)
		{
			cout << " 이미 존재하는 ID입니다. ... " << endl;
			return;
		}
	}
	//여기까지 ID 중복체크 위한 코드

	cout << " 이    름 : ";		cin >> tName;
	cout << " 입 금 액 : ";		cin >> balance;
	cout << endl;

	_acnt->SetId(id);
	_acnt->SetBalance(balance);
	_acnt->SetName(tName);

	SetIndex(GetIndex() + 1);
}

void Payment::Deposit(Account* _acnt)
{
	int money;
	int id;

	cout << endl;
	//POINT 3 !!!! 
	//정규표현식 사용해서 나중에 int형이 아닌 계좌 id가 들어온다면 튕겨내게!
	cout << " 계좌  ID : ";		cin >> id;

	try {
		if (!IsPositiveInt(to_string(id)))
		{
			//ErrorCode 0 : id 형식이 양의 정수가 아님
			throw 0;
		}
		if (!HasId(_acnt, id))
		{
			//ErrorCode 2 : 존재하지 않는 id 에 접근하려 함
			throw 2;
		}
	}
	catch (int ex) {
		if (ex == 0)
		{
			cout << " ID의 형식이 잘못되었습니다. ... " << endl;
			return;
		}
		else if (ex == 2)
		{
			cout << " 존재하지 않는 ID입니다. ... " << endl;
			return;
		}
	}

	cout << " 입 금 액 : ";
	cin >> money;

	//만약 입금액이 0원보다 작다면
	if (money <= 0)
	{
		cout << " 입금 금액은 0보다 작거나 같을 수 없습니다..." << endl;
		return;
	}
	//입금을 중지하고 함수를 종료하라

	_acnt->SetBalance(_acnt->GetBalance() + money);
	cout << " 입금 완료 " << endl;
}

void Payment::WithDraw(Account* _acnt)
{
	int money;
	int id;

	cout << endl;
	//POINT 3 !!!! 
	//정규표현식 사용해서 나중에 int형이 아닌 계좌 id가 들어온다면 튕겨내게!
	cout << " 계좌  ID : ";		cin >> id;

	try {
		if (!IsPositiveInt(to_string(id)))
		{
			//ErrorCode 0 : id 형식이 양의 정수가 아님
			throw 0;
		}
		if (!HasId(_acnt, id))
		{
			//ErrorCode 2 : 존재하지 않는 id 에 접근하려 함
			throw 2;
		}
	}
	catch (int ex) {
		if (ex == 0)
		{
			cout << " ID의 형식이 잘못되었습니다. ... " << endl;
			return;
		}
		else if (ex == 2)
		{
			cout << " 존재하지 않는 ID입니다. ... " << endl;
			return;
		}
	}

	cout << " 출 금 액 : ";		cin >> money;
	if (money <= 0)
	{
		cout << " 출금 금액은 0보다 작거나 같을 수 없습니다..." << endl;
		return;
	}

	if (_acnt->GetBalance() < money)
	{
		cout << " 잔액 부족 " << endl;
		return;
	}

	_acnt->SetBalance(_acnt->GetBalance() - money);
	cout << " 출금 완료 " << endl;
	return;
}

void Payment::Inquire(Account* _acnt)
{
	string tId;
	cout << endl;

	cout << "----- 계좌 -----" << endl;
	cout << " 계좌  ID : " << _acnt->GetId() << endl;
	cout << " 이    름 : " << _acnt->GetName() << endl;
	cout << " 잔    액 : " << _acnt->GetBalance() << endl;
	cout << endl;
}

#endif