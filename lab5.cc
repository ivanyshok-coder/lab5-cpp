#include "lab5.h"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>

namespace lab5 {

namespace {

constexpr int kYoungAge = 4;
constexpr int kOldAge = 10;

// Opens `path` for reading. Prints an error and returns false on failure.
bool OpenForRead(const std::string& path, std::ios_base::openmode mode,
                 std::ifstream& in) {
  in.open(path, mode);
  if (!in.is_open()) {
    std::cerr << "Error: cannot open file for reading: " << path << '\n';
    return false;
  }
  return true;
}

// Opens `path` for writing. Prints an error and returns false on failure.
bool OpenForWrite(const std::string& path, std::ios_base::openmode mode,
                  std::ofstream& out) {
  out.open(path, mode);
  if (!out.is_open()) {
    std::cerr << "Error: cannot open file for writing: " << path << '\n';
    return false;
  }
  return true;
}

// Checks the stream state after writing and prints the result message.
bool FinishWrite(const std::string& path, std::ofstream& out) {
  out.flush();
  if (!out.good()) {
    std::cerr << "Error: failed while writing to file: " << path << '\n';
    return false;
  }
  std::cout << "Data written to file: " << path << '\n';
  return true;
}

// Reads all ints from a binary file into `data`.
bool ReadBinaryInts(const std::string& path, std::vector<int>& data) {
  std::ifstream in;
  if (!OpenForRead(path, std::ios::binary, in)) {
    return false;
  }
  data.clear();
  int value = 0;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    data.push_back(value);
  }
  if (!in.eof()) {
    std::cerr << "Error: failed while reading file: " << path << '\n';
    return false;
  }
  std::cout << "Data read from file: " << path << '\n';
  return true;
}

// Creates a Toy; the name is truncated if it does not fit.
Toy MakeToy(const char* name, int price, int min_age, int max_age) {
  Toy toy{};
  std::strncpy(toy.name, name, kToyNameSize - 1);
  toy.price = price;
  toy.min_age = min_age;
  toy.max_age = max_age;
  return toy;
}

}  // namespace

bool Lab5::FillBinaryFile(const std::string& path, int count, int min_value,
                          int max_value) {
  std::ofstream out;
  if (!OpenForWrite(path, std::ios::binary, out)) {
    return false;
  }
  std::random_device device;
  std::mt19937 generator(device());
  std::uniform_int_distribution<int> distribution(min_value, max_value);
  int value = 0;
  for (int i = 0; i < count; ++i) {
    value = distribution(generator);
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
  return FinishWrite(path, out);
}

bool Lab5::Task1(const std::string& source_path,
                 const std::string& result_path) {
  std::vector<int> data;
  if (!ReadBinaryInts(source_path, data)) {
    return false;
  }
  if (data.empty()) {
    std::cerr << "Error: source file is empty: " << source_path << '\n';
    return false;
  }
  std::ofstream out;
  if (!OpenForWrite(result_path, std::ios::binary, out)) {
    return false;
  }
  const int count = static_cast<int>(data.size());
  const std::streamsize int_size = static_cast<std::streamsize>(sizeof(int));
  for (int k = 1; k <= count; ++k) {
    out.write(reinterpret_cast<const char*>(data.data()), k * int_size);
  }
  return FinishWrite(result_path, out);
}

bool Lab5::Task2(const std::string& path, int n, int& row_number) {
  if (n <= 0) {
    std::cerr << "Error: matrix size must be positive\n";
    return false;
  }
  std::vector<int> data;
  if (!ReadBinaryInts(path, data)) {
    return false;
  }
  std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));
  const int64_t total = static_cast<int64_t>(n) * n;
  const int64_t size = static_cast<int64_t>(data.size());
  const int64_t limit = size < total ? size : total;
  for (int64_t k = 0; k < limit; ++k) {
    matrix[k / n][k % n] = data[k];
  }

  std::cout << "Matrix " << n << "x" << n << ":\n";
  int64_t row_sum = 0;
  int64_t best_diff = std::numeric_limits<int64_t>::max();
  int best_row = 0;
  for (int i = 0; i < n; ++i) {
    row_sum = 0;
    for (int j = 0; j < n; ++j) {
      row_sum += matrix[i][j];
      std::cout << matrix[i][j] << '\t';
    }
    std::cout << "| sum = " << row_sum << '\n';
    if (std::abs(row_sum) < best_diff) {
      best_diff = std::abs(row_sum);
      best_row = i;
    }
  }
  row_number = best_row + 1;
  return true;
}

bool Lab5::FillToysFile(const std::string& path) {
  std::ofstream out;
  if (!OpenForWrite(path, std::ios::binary, out)) {
    return false;
  }
  const Toy toys[] = {
      MakeToy("Teddy bear", 1200, 0, 12), MakeToy("Puzzle", 450, 3, 8),
      MakeToy("Lego set", 3500, 4, 14),   MakeToy("Doll", 900, 3, 10),
      MakeToy("Rattle", 150, 0, 2),       MakeToy("Board game", 1100, 6, 14),
      MakeToy("Football", 700, 4, 10),
  };
  const int count = static_cast<int>(sizeof(toys) / sizeof(toys[0]));
  for (int i = 0; i < count; ++i) {
    out.write(reinterpret_cast<const char*>(&toys[i]), sizeof(toys[i]));
  }
  return FinishWrite(path, out);
}

bool Lab5::Task3(const std::string& path, std::vector<std::string>& names) {
  std::ifstream in;
  if (!OpenForRead(path, std::ios::binary, in)) {
    return false;
  }
  names.clear();
  Toy toy{};
  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    if (toy.min_age <= kYoungAge && toy.max_age >= kOldAge) {
      names.push_back(toy.name);
    }
  }
  if (!in.eof()) {
    std::cerr << "Error: failed while reading file: " << path << '\n';
    return false;
  }
  std::cout << "Data read from file: " << path << '\n';
  return true;
}

bool Lab5::FillTextFileOnePerLine(const std::string& path, int count,
                                  int min_value, int max_value) {
  std::ofstream out;
  if (!OpenForWrite(path, std::ios::out, out)) {
    return false;
  }
  std::random_device device;
  std::mt19937 generator(device());
  std::uniform_int_distribution<int> distribution(min_value, max_value);
  for (int i = 0; i < count; ++i) {
    out << distribution(generator) << '\n';
  }
  return FinishWrite(path, out);
}

bool Lab5::Task4(const std::string& path, int64_t& product) {
  std::ifstream in;
  if (!OpenForRead(path, std::ios::in, in)) {
    return false;
  }
  int value = 0;
  if (!(in >> value)) {
    std::cerr << "Error: file is empty or has no integers: " << path << '\n';
    return false;
  }
  int min_value = value;
  int max_value = value;
  while (in >> value) {
    if (value < min_value) {
      min_value = value;
    }
    if (value > max_value) {
      max_value = value;
    }
  }
  if (!in.eof()) {
    std::cerr << "Error: invalid data in file: " << path << '\n';
    return false;
  }
  std::cout << "Data read from file: " << path << '\n';
  std::cout << "Minimum = " << min_value << ", maximum = " << max_value
            << '\n';
  product = static_cast<int64_t>(min_value) * max_value;
  return true;
}

bool Lab5::FillTextFileSeveralPerLine(const std::string& path, int lines,
                                      int max_per_line, int min_value,
                                      int max_value) {
  std::ofstream out;
  if (!OpenForWrite(path, std::ios::out, out)) {
    return false;
  }
  std::random_device device;
  std::mt19937 generator(device());
  std::uniform_int_distribution<int> value_distribution(min_value, max_value);
  std::uniform_int_distribution<int> count_distribution(1, max_per_line);
  int per_line = 0;
  for (int i = 0; i < lines; ++i) {
    per_line = count_distribution(generator);
    for (int j = 0; j < per_line; ++j) {
      if (j > 0) {
        out << ' ';
      }
      out << value_distribution(generator);
    }
    out << '\n';
  }
  return FinishWrite(path, out);
}

bool Lab5::Task5(const std::string& path, int& odd_count) {
  std::ifstream in;
  if (!OpenForRead(path, std::ios::in, in)) {
    return false;
  }
  odd_count = 0;
  int value = 0;
  while (in >> value) {
    if (value % 2 != 0) {
      ++odd_count;
    }
  }
  if (!in.eof()) {
    std::cerr << "Error: invalid data in file: " << path << '\n';
    return false;
  }
  std::cout << "Data read from file: " << path << '\n';
  return true;
}

bool Lab5::FillSampleTextFile(const std::string& path) {
  std::ofstream out;
  if (!OpenForWrite(path, std::ios::out, out)) {
    return false;
  }
  const char* const lines[] = {
      "The quick brown fox",
      "jumps over the lazy dog.",
      "",
      "Files are fun!",
      "Google C++ Style Guide",
  };
  const int count = static_cast<int>(sizeof(lines) / sizeof(lines[0]));
  for (int i = 0; i < count; ++i) {
    out << lines[i] << '\n';
  }
  return FinishWrite(path, out);
}

bool Lab5::Task6(const std::string& source_path,
                 const std::string& result_path) {
  std::ifstream in;
  if (!OpenForRead(source_path, std::ios::in, in)) {
    return false;
  }
  std::ofstream out;
  if (!OpenForWrite(result_path, std::ios::out, out)) {
    return false;
  }
  std::string line;
  while (std::getline(in, line)) {
    out << line.size() << '\n';
  }
  if (!in.eof()) {
    std::cerr << "Error: failed while reading file: " << source_path << '\n';
    return false;
  }
  std::cout << "Data read from file: " << source_path << '\n';
  return FinishWrite(result_path, out);
}

bool Lab5::PrintBinaryFile(const std::string& path) {
  std::vector<int> data;
  if (!ReadBinaryInts(path, data)) {
    return false;
  }
  const int count = static_cast<int>(data.size());
  for (int i = 0; i < count; ++i) {
    std::cout << data[i] << ' ';
  }
  std::cout << '\n';
  return true;
}

bool Lab5::PrintTextFile(const std::string& path) {
  std::ifstream in;
  if (!OpenForRead(path, std::ios::in, in)) {
    return false;
  }
  std::string line;
  while (std::getline(in, line)) {
    std::cout << line << '\n';
  }
  if (!in.eof()) {
    std::cerr << "Error: failed while reading file: " << path << '\n';
    return false;
  }
  return true;
}

}  // namespace lab5
