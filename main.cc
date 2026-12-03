#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "lab5.h"

namespace {

constexpr char kTask1Source[] = "task1_source.bin";
constexpr char kTask1Result[] = "task1_result.bin";
constexpr char kTask2Source[] = "task2_source.bin";
constexpr char kTask3Source[] = "task3_toys.bin";
constexpr char kTask4Source[] = "task4_source.txt";
constexpr char kTask5Source[] = "task5_source.txt";
constexpr char kTask6Source[] = "task6_source.txt";
constexpr char kTask6Result[] = "task6_result.txt";

bool RunTask1() {
  std::cout << "=== Task 1 ===\n";
  if (!lab5::Lab5::FillBinaryFile(kTask1Source, 5, -50, 50)) {
    return false;
  }
  std::cout << "Source file:\n";
  if (!lab5::Lab5::PrintBinaryFile(kTask1Source)) {
    return false;
  }
  if (!lab5::Lab5::Task1(kTask1Source, kTask1Result)) {
    return false;
  }
  std::cout << "Result file:\n";
  return lab5::Lab5::PrintBinaryFile(kTask1Result);
}

bool RunTask2() {
  std::cout << "\n=== Task 2 ===\n";
  // 12 numbers for a 4x4 matrix: the last 4 elements will be zeros.
  if (!lab5::Lab5::FillBinaryFile(kTask2Source, 12, -20, 20)) {
    return false;
  }
  int row_number = 0;
  if (!lab5::Lab5::Task2(kTask2Source, 4, row_number)) {
    return false;
  }
  std::cout << "Row with the sum closest to zero: " << row_number << '\n';
  return true;
}

bool RunTask3() {
  std::cout << "\n=== Task 3 ===\n";
  if (!lab5::Lab5::FillToysFile(kTask3Source)) {
    return false;
  }
  std::vector<std::string> names;
  if (!lab5::Lab5::Task3(kTask3Source, names)) {
    return false;
  }
  if (names.empty()) {
    std::cout << "There are no toys suitable for 4 and 10 years old.\n";
    return true;
  }
  std::cout << "Toys for both 4 and 10 years old:\n";
  const int count = static_cast<int>(names.size());
  for (int i = 0; i < count; ++i) {
    std::cout << "  " << names[i] << '\n';
  }
  return true;
}

bool RunTask4() {
  std::cout << "\n=== Task 4 ===\n";
  if (!lab5::Lab5::FillTextFileOnePerLine(kTask4Source, 10, -100, 100)) {
    return false;
  }
  std::cout << "Source file:\n";
  if (!lab5::Lab5::PrintTextFile(kTask4Source)) {
    return false;
  }
  int64_t product = 0;
  if (!lab5::Lab5::Task4(kTask4Source, product)) {
    return false;
  }
  std::cout << "Product of max and min = " << product << '\n';
  return true;
}

bool RunTask5() {
  std::cout << "\n=== Task 5 ===\n";
  if (!lab5::Lab5::FillTextFileSeveralPerLine(kTask5Source, 5, 6, -100,
                                              100)) {
    return false;
  }
  std::cout << "Source file:\n";
  if (!lab5::Lab5::PrintTextFile(kTask5Source)) {
    return false;
  }
  int odd_count = 0;
  if (!lab5::Lab5::Task5(kTask5Source, odd_count)) {
    return false;
  }
  std::cout << "Number of odd elements = " << odd_count << '\n';
  return true;
}

bool RunTask6() {
  std::cout << "\n=== Task 6 ===\n";
  if (!lab5::Lab5::FillSampleTextFile(kTask6Source)) {
    return false;
  }
  std::cout << "Source file:\n";
  if (!lab5::Lab5::PrintTextFile(kTask6Source)) {
    return false;
  }
  if (!lab5::Lab5::Task6(kTask6Source, kTask6Result)) {
    return false;
  }
  std::cout << "Result file (line lengths):\n";
  return lab5::Lab5::PrintTextFile(kTask6Result);
}

}  // namespace

int main() {
  if (!RunTask1() || !RunTask2() || !RunTask3() || !RunTask4() ||
      !RunTask5() || !RunTask6()) {
    return 1;
  }
  return 0;
}
