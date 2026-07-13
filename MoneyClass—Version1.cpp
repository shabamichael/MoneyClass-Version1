#include <iostream>
#include <cctype>
#include <cstdlib>
using namespace std;

class Money
{
public:
	friend Money add(Money amount1, Money amount2);
	friend bool equal(Money amount1, Money amount2);
	Money();
	Money(long dollars, int cents);
	Money(long dollars);
	double getValue();
	void input(istream& ins);
	void output(ostream& outs);


private:
	long allCents;
	int digitToInt(char c);

};
int main()
{
	
	Money yourAmount, myAmount(10, 9), ourAmount;
	cout << "Enter an amount of money: ";
	yourAmount.input(cin);
	cout << "Your  amount is ";
	yourAmount.output(cout);
	cout << endl;
	cout << "My amount is ";
	myAmount.output(cout);
	cout << endl;
	if (equal(yourAmount, myAmount))
		cout << "We have the same amounts.\n";
	else
		cout << "One of us is richer.\n";
	ourAmount = add(yourAmount, myAmount);
	yourAmount.output(cout);
	cout << " + ";
	myAmount.output(cout);
	cout << " equals ";
	ourAmount.output(cout);
	cout << endl;

	return 0;
}
Money::Money(long dollars , int cents) {
	if (dollars * cents < 0)
	{
		cout << "Illegal values for dollars and cent.\n";
		exit(1);
	}
	allCents = dollars * 100 + cents;
}

void Money::input(istream& ins)
{
	char oneChar, decimalPoint, digit1, digit2;
	long dollars;
	int cents;
	bool negative;

	ins >> oneChar;
	if (oneChar == ' ')
	{
		negative = true;
		ins >> oneChar;
	}
	else
		negative = false;
	
	ins >> dollars >> decimalPoint >> digit1 >> digit2;

	if (oneChar != '$' || decimalPoint != '.' || !isdigit(digit1) || !isdigit(digit2))
	{
		cout << "Error illegal form for money input\n";
		exit(1);
	}
	cents = digitToInt(digit1) * 10 + digitToInt(digit2);
	allCents = dollars * 100 + cents;
	if (negative)
		allCents = -allCents;
}
void Money::output(ostream& outs)
{
	long positiveCents, dollars, cents;
	positiveCents = labs(allCents);
	dollars = positiveCents / 100;
	cents = positiveCents % 100;

	if (allCents < 0)
		outs << "-$" << dollars << '.';
	else
		outs << "$" << dollars << '.';
	if (cents < 0)
		outs << '0';
	outs << cents;
}
bool equal(Money amount1, Money amount2)
{
	return (amount1.allCents == amount2.allCents);
}
Money add(Money amount1, Money amount2)
{
	Money temp;
	temp.allCents = amount1.allCents + amount2.allCents;
	return temp;
}

int Money:: digitToInt(char c)
{
	return (static_cast<int>(c) - static_cast<int>('0'));
}

Money::Money() :allCents(0)
{
	allCents = 0;
}

Money::Money(long dollars):allCents(dollars * 100)
{
	 
}

double Money::getValue()
{
	return(allCents * 0.01);
}

