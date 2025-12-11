#include <iostream>
#include <string>
using namespace std;

class PaymentBase {
public:
    virtual double CalcAccrued() = 0;
    virtual double CalcWithheld() = 0;
    virtual double CalcToHand() = 0;
    virtual int GetExperience() = 0;
    virtual void Print() = 0;
};

class Payment : public PaymentBase
{
    string fio;
    double salary;
    int yearIn;
    double bonus;
    int workedDays;
    int daysMonth;

    double accrued;
    double withheld;
    double tax;

public:
    Payment(string f, double s, int y, double b, int wd, int dm)
        : fio(f), salary(s), yearIn(y), bonus(b), workedDays(wd), daysMonth(dm)
    {
        accrued = withheld = tax = 0;
    }

    int GetExperience() {
        time_t t = time(0);
        tm* now = localtime(&t);
        return (now->tm_year + 1900) - yearIn;
    }

    double CalcAccrued() {
        double base = salary * workedDays / daysMonth;
        double add = base * (bonus / 100.0);
        accrued = base + add;
        return accrued;
    }

    double CalcWithheld() {
        tax = accrued * 0.13;
        double pension = accrued * 0.01;
        withheld = tax + pension;
        return withheld;
    }

    double CalcToHand() {
        return accrued - withheld;
    }

    void Print() {
        cout << "ФИО: " << fio << endl;
        cout << "Стаж: " << GetExperience() << " лет" << endl;
        cout << "Начислено: " << accrued << endl;
        cout << "Удержано: " << withheld << endl;
        cout << "Подоходный налог: " << tax << endl;
        cout << "К выдаче: " << CalcToHand() << endl;
    }
};

int main()
{
    Payment p("Иванов Иван Иванович", 10000, 2015, 10, 18, 22);

    p.CalcAccrued();
    p.CalcWithheld();
    p.Print();

    return 0;
}
