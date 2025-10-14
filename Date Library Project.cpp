#include <iostream>

// My Date library
#include "clsDate.h"
#include "clsPeriod.h"

using namespace std;

int main()
{
    clsDate Date1;
    Date1.Print();

    clsDate Date2("11/07/2003");
    Date2.Print();

    clsDate Date3(30, 11, 2025);
    Date3.Print();

    clsDate Date4(250, 2022);
    Date4.Print();

    cout << endl;

    cout << "Date1 After Adding One day: ";
    Date2.AddOneDay();
    Date2.Print();

    clsPeriod Period1(Date1, Date3);
    cout << "\nPeriod Length (Including End Date) is: ";
    cout << Period1.PeriodLengthInDays(Period1, true) << endl;

    cout << endl;

    return 0;
}