#include <iostream>
#include <vector>
#include <string>

int calculate_doomsday(int year) {
  std::vector<int> ANCHORS = {3, 1, 6, 4};
  int anchor_day = ANCHORS[(year / 100) % 4];

  int doomsday = year % 100;
  if (doomsday & 1) doomsday += 11;
  doomsday /= 2;
  if (doomsday & 1) doomsday += 11;
  doomsday = 7 - (doomsday % 7);
  doomsday = (anchor_day + doomsday) % 7;

  return doomsday;
}

bool is_leap_year(int year) {
  if (year % 400 == 0) return true;  
  if (year % 100 == 0) return false;
  return (year % 4 == 0);
}

int calculate_day(int date, int month, int year) {
  std::vector<int> doomsdate = {-1, 3, 28, 14, 4, 9, 6, 11, 8, 5, 10, 7, 12};
  if (is_leap_year(year)) {
    doomsdate[1]++;
    doomsdate[2]++;
  } 

  int doomsday = calculate_doomsday(year);
  int offset = (date - doomsdate[month]) % 7;
  if (offset < 0) offset += 7;

  int day_of_the_week = (doomsday + offset) % 7;

  return day_of_the_week;
}

int main() {
  int date, month, year;

  std::cout << "Enter the year: ";
  std::cin >> year;

  std::cout << "Enter the month: ";
  std::cin >> month;
  std::cout << "Enter the date: ";
  std::cin >> date;

  std::vector<std::string> DAYS = {"Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
  std::cout << "The doomsday of " << year << " is " << DAYS[calculate_doomsday(year)] << std::endl;

  std::cout << "The day of " << date << "/" << month << "/" << year << " is " << DAYS[calculate_day(date, month, year)] << std::endl;

  return 0;
}
