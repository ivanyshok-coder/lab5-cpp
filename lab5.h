#ifndef LAB5_H_
#define LAB5_H_

#include <cstdint>
#include <string>
#include <vector>

namespace lab5 {

// Size of the toy name buffer, including the terminating '\0'.
constexpr int kToyNameSize = 32;

// A toy record. It is stored in a binary file as is.
struct Toy {
  char name[kToyNameSize];
  int price;    // Price in rubles.
  int min_age;  // Lower age bound (inclusive).
  int max_age;  // Upper age bound (inclusive).
};

// Solutions of laboratory work 5 (variant 8) as static methods.
//
// Every method that works with files checks that the file was opened,
// prints an error message to std::cerr on failure and returns false.
// On success a message about the read/written data is printed to std::cout.
class Lab5 {
 public:
  Lab5() = delete;
  Lab5(const Lab5&) = delete;
  Lab5& operator=(const Lab5&) = delete;

  // Task 1 (binary files).
  // Fills a binary file with `count` random ints from [min_value, max_value].
  static bool FillBinaryFile(const std::string& path, int count,
                             int min_value, int max_value);

  // Writes to `result_path` the first element of `source_path`, then the
  // first two, then the first three, and so on up to all elements.
  static bool Task1(const std::string& source_path,
                    const std::string& result_path);

  // Task 2 (binary files).
  // Copies the ints of `path` to an n x n matrix (missing elements are
  // zeros) and finds the row whose sum is the closest to zero.
  // `row_number` is 1-based.
  static bool Task2(const std::string& path, int n, int& row_number);

  // Task 3 (binary files and structs).
  // Fills a binary file with a fixed set of Toy records.
  static bool FillToysFile(const std::string& path);

  // Collects names of toys suitable for both 4-year-old and 10-year-old
  // children.
  static bool Task3(const std::string& path,
                    std::vector<std::string>& names);

  // Task 4 (text files).
  // Fills a text file with `count` random ints, one per line.
  static bool FillTextFileOnePerLine(const std::string& path, int count,
                                     int min_value, int max_value);

  // Computes the product of the maximum and the minimum elements.
  static bool Task4(const std::string& path, int64_t& product);

  // Task 5 (text files).
  // Fills a text file with `lines` lines, each containing from 1 to
  // `max_per_line` random ints separated by spaces.
  static bool FillTextFileSeveralPerLine(const std::string& path, int lines,
                                         int max_per_line, int min_value,
                                         int max_value);

  // Counts odd elements of the file.
  static bool Task5(const std::string& path, int& odd_count);

  // Task 6 (text files).
  // Fills a text file with a sample text.
  static bool FillSampleTextFile(const std::string& path);

  // Writes to `result_path` the length of every line of `source_path`,
  // one number per line.
  static bool Task6(const std::string& source_path,
                    const std::string& result_path);

  // Prints ints of a binary file to std::cout.
  static bool PrintBinaryFile(const std::string& path);

  // Prints a text file to std::cout.
  static bool PrintTextFile(const std::string& path);
};

}  // namespace lab5

#endif  // LAB5_H_
