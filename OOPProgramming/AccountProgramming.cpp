#include "Account_function.cpp"
#include "Payment_function.cpp"

using namespace::std;
using std::string;

int main(void)
{
	int choice;
	Payment payment;


	//프로그램 종료 시까지 계좌 정보를 유지하여 기능 동작 하도록 무한반복
	//POINT 2!!! -> 추후 DB? 연동으로 프로그램 종료해도 이전 동작한 값 남아있도록 해보자.
	while (true)
	{
		payment.PrintMenu();

		cout << " 선택 : ";
		cin >> choice;

		switch (choice)
		{
		case MAKE:
			payment.MakeAccount(payment.GetAcnt());
			break;
		case DEPOSIT:
			payment.Deposit(payment.GetAcnt());
			break;
		case WITHDRAW:
			payment.WithDraw(payment.GetAcnt());
			break;
		case INQUIRE:
			payment.Inquire(payment.GetAcnt());
			break;
		case EXIT:
			cout << "Exit Program..." << endl;
			return 0;
		default:
			cout << " Illegal selection.." << endl;
		}
	}

	return 0;
}
