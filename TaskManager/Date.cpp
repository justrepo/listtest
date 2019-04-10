//
// Created by nikita on 2/20/19.
//

#include "Date.h"

template<>
Date<Precision::DAY>::Date(int year, unsigned day) : year(year), day(day), nextYear(year), nextDay(day) {}

template<Precision prec>
int Date<prec>::getYear() const {
  return year;
}

template<Precision prec>
unsigned Date<prec>::getDay() const {
  return day;
}

template<>
Date<Precision::WEEK>::Date(int year, unsigned day) : year(year), day(day), nextYear(year),
                                                      nextDay(getNextWeekStart(year, day)) {}

template<>
Date<Precision::MONTH>::Date(int year, unsigned day) : year(year), day(day), nextYear(year),
                                                       nextDay(getNextMonthStartByDay(year, day)) {}

template<>
Date<Precision::YEAR>::Date(int year, unsigned day) : year(year), day(day), nextYear(year + 1), nextDay(0) {}