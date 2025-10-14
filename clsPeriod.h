#pragma once

#include <iostream>
#include "clsDate.h"

using namespace std;

class clsPeriod
{
private:
	enum enCompareDate { Before = -1, Equal = 0, After = 1 };

public:
	clsDate StartDate;
	clsDate EndDate;

	clsPeriod(clsDate StartDate, clsDate EndDate) {
		this->StartDate = StartDate;
		this->EndDate = EndDate;
	}

	static bool IsOverlapPeriods(clsPeriod Period1, clsPeriod Period2) {

		if ((clsDate::CompareDates(Period1.EndDate, Period2.StartDate) == -1) || (clsDate::CompareDates(Period2.EndDate, Period1.StartDate) == -1))
			return false;
		else
			return true;
	}

	bool IsOverlapPeriods(clsPeriod Period2) {
		return IsOverlapPeriods(*this, Period2);
	}

	static int PeriodLengthInDays(clsPeriod Period, bool IncludeEndDay = false) {
		return clsDate::GetDifferenceInDays(Period.StartDate, Period.EndDate, IncludeEndDay);
	}

	int PeriodLengthInDays(bool IncludeEndDay = false) {
		return PeriodLengthInDays(*this);
	}

	static bool IsDateInPeriod(clsPeriod Period, clsDate Date) {

		return (clsDate::CompareDates(Period.StartDate, Date) == Before && clsDate::CompareDates(Period.EndDate, Date) == After);
	}

	bool IsDateInPeriod(clsDate Date) {
		return IsDateInPeriod(*this, Date);
	}

	static int CountOverlapDays(clsPeriod Period1, clsPeriod Period2) {
		int Period1Length = PeriodLengthInDays(Period1, true);
		int Period2Length = PeriodLengthInDays(Period2, true);
		int OverlapDays = 0;

		if (!IsOverlapPeriods(Period1, Period2))
			return 0;

		if (Period1Length < Period2Length) {
			while (clsDate::CompareDates(Period1.StartDate, Period1.EndDate) != 1) {
				if (IsDateInPeriod(Period2, Period1.StartDate))
					OverlapDays++;

				Period1.StartDate = clsDate::AddOneDay(Period1.StartDate);
			}
		}
		else {
			while (clsDate::CompareDates(Period2.StartDate, Period2.EndDate) != 1) {
				if (IsDateInPeriod(Period1, Period2.StartDate))
					OverlapDays++;

				Period1.StartDate = clsDate::AddOneDay(Period2.StartDate);
			}
		}

		return OverlapDays;
	}

	int CountOverlapDays(clsPeriod Period2) {
		return CountOverlapDays(*this, Period2);
	}
};