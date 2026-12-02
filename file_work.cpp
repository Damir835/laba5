#include "file_work.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <fstream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::mt19937 CreateRandomEngine() {
  std::random_device random_device;
  return std::mt19937(random_device());
}

void CheckOutput(const std::ofstream& output,
                 const std::string& file_name) {
  if (!output) {
    throw std::runtime_error("Не удалось записать файл: " + file_name);
  }
}

std::ifstream OpenBinaryInput(const std::string& file_name) {
  std::ifstream input(file_name, std::ios::binary);
  if (!input) {
    throw std::runtime_error("Не удалось открыть файл: " + file_name);
  }
  return input;
}

std::ofstream OpenBinaryOutput(const std::string& file_name) {
  std::ofstream output(file_name, std::ios::binary | std::ios::trunc);
  if (!output) {
    throw std::runtime_error("Не удалось создать файл: " + file_name);
  }
  return output;
}

std::ifstream OpenTextInput(const std::string& file_name) {
  std::ifstream input(file_name);
  if (!input) {
    throw std::runtime_error("Не удалось открыть файл: " + file_name);
  }
  return input;
}

std::ofstream OpenTextOutput(const std::string& file_name) {
  std::ofstream output(file_name, std::ios::trunc);
  if (!output) {
    throw std::runtime_error("Не удалось создать файл: " + file_name);
  }
  return output;
}

void ValidateDivisor(int divisor) {
  if (divisor == 0) {
    throw std::invalid_argument("Делитель k не может быть равен нулю.");
  }
}

void EnsureDifferentFiles(const std::string& input_name,
                          const std::string& output_name) {
  if (input_name == output_name) {
    throw std::invalid_argument(
        "Исходный и результирующий файлы должны иметь разные имена.");
  }
}

bool ContainsRussianLetter(const std::string& line) {
  for (std::size_t index = 0; index < line.size(); ++index) {
    const unsigned char first =
        static_cast<unsigned char>(line[index]);

    if ((first == 0xD0 || first == 0xD1) &&
        index + 1 < line.size()) {
      const unsigned char second =
          static_cast<unsigned char>(line[index + 1]);
      if ((second & 0xC0) == 0x80) {
        return true;
      }
    }
  }
  return false;
}

long long CheckedMultiply(long long left, long long right) {
  if (left == 0 || right == 0) {
    return 0;
  }
  if (left == -1 &&
      right == std::numeric_limits<long long>::min()) {
    throw std::overflow_error("Переполнение при вычислении произведения.");
  }
  if (right == -1 &&
      left == std::numeric_limits<long long>::min()) {
    throw std::overflow_error("Переполнение при вычислении произведения.");
  }
  if (left > 0) {
    if ((right > 0 &&
         left > std::numeric_limits<long long>::max() / right) ||
        (right < 0 &&
         right < std::numeric_limits<long long>::min() / left)) {
      throw std::overflow_error("Переполнение при вычислении произведения.");
    }
  } else {
    if ((right > 0 &&
         left < std::numeric_limits<long long>::min() / right) ||
        (right < 0 &&
         left < std::numeric_limits<long long>::max() / right)) {
      throw std::overflow_error("Переполнение при вычислении произведения.");
    }
  }
  return left * right;
}

}

void FileWork::FillTask1File(const std::string& file_name,
                             std::size_t count) {
  std::ofstream output = OpenBinaryOutput(file_name);
  std::mt19937 engine = CreateRandomEngine();
  std::uniform_int_distribution<int> distribution(-100, 100);

  for (std::size_t index = 0; index < count; ++index) {
    const int value = distribution(engine);
    output.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
  CheckOutput(output, file_name);
}

std::vector<int> FileWork::CopyMultiples(
    const std::string& input_name, const std::string& output_name,
    int divisor) {
  ValidateDivisor(divisor);
  EnsureDifferentFiles(input_name, output_name);
  std::ifstream input = OpenBinaryInput(input_name);
  std::ofstream output = OpenBinaryOutput(output_name);
  std::vector<int> result;
  int value = 0;

  while (input.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    if (value % divisor == 0) {
      output.write(reinterpret_cast<const char*>(&value), sizeof(value));
      result.push_back(value);
    }
  }
  if (!input.eof()) {
    throw std::runtime_error("Ошибка чтения бинарного файла: " + input_name);
  }
  CheckOutput(output, output_name);
  return result;
}

void FileWork::FillTask2File(const std::string& file_name,
                             std::size_t count) {
  std::ofstream output = OpenBinaryOutput(file_name);
  std::mt19937 engine = CreateRandomEngine();
  std::uniform_int_distribution<int> distribution(-50, 50);

  for (std::size_t index = 0; index < count; ++index) {
    const int value = distribution(engine);
    output.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
  CheckOutput(output, file_name);
}

std::vector<int> FileWork::ReplaceColumnsWithMinimumSumColumn(
    const std::string& file_name, std::size_t matrix_size) {
  if (matrix_size == 0 ||
      matrix_size > std::numeric_limits<std::size_t>::max() / matrix_size) {
    throw std::invalid_argument("Некорректный размер матрицы.");
  }

  std::vector<int> matrix(matrix_size * matrix_size, 0);
  std::ifstream input = OpenBinaryInput(file_name);
  for (int& value : matrix) {
    if (!input.read(reinterpret_cast<char*>(&value), sizeof(value))) {
      if (!input.eof()) {
        throw std::runtime_error("Ошибка чтения бинарного файла.");
      }
      break;
    }
  }

  std::vector<long long> column_sums(matrix_size, 0);
  for (std::size_t row = 0; row < matrix_size; ++row) {
    for (std::size_t column = 0; column < matrix_size; ++column) {
      column_sums[column] += matrix[row * matrix_size + column];
    }
  }

  const std::size_t min_column = static_cast<std::size_t>(
      std::distance(column_sums.begin(),
                    std::min_element(column_sums.begin(),
                                     column_sums.end())));

  for (std::size_t row = 0; row < matrix_size; ++row) {
    const int replacement = matrix[row * matrix_size + min_column];
    for (std::size_t column = 0; column < matrix_size; ++column) {
      matrix[row * matrix_size + column] = replacement;
    }
  }
  return matrix;
}

void FileWork::FillTask3File(const std::string& file_name,
                             std::size_t count) {
  std::ofstream output = OpenBinaryOutput(file_name);
  std::mt19937 engine = CreateRandomEngine();
  std::uniform_real_distribution<double> price_distribution(100.0, 5000.0);
  std::uniform_int_distribution<int> min_age_distribution(1, 10);
  std::uniform_int_distribution<int> age_range_distribution(1, 8);
  const std::array<std::string, 4> names = {
      "Конструктор Lego", "Конструктор магнитный",
      "Конструктор деревянный", "Конструктор металлический"};

  for (std::size_t index = 0; index < count; ++index) {
    Toy toy{};
    const std::string& name = names[index % names.size()];
    std::strncpy(toy.name, name.c_str(), sizeof(toy.name) - 1);
    toy.price_rub = price_distribution(engine);
    toy.min_age = min_age_distribution(engine);
    toy.max_age = toy.min_age + age_range_distribution(engine);
    output.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
  }
  CheckOutput(output, file_name);
}

double FileWork::FindMostExpensiveConstructor(
    const std::string& file_name, std::string* constructor_name) {
  if (constructor_name == nullptr) {
    throw std::invalid_argument("Не задан адрес для названия конструктора.");
  }

  std::ifstream input = OpenBinaryInput(file_name);
  Toy toy{};
  bool found = false;
  double max_price = 0.0;

  while (input.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    if (std::strncmp(toy.name, "Конструктор", 11) == 0 &&
        (!found || toy.price_rub > max_price)) {
      found = true;
      max_price = toy.price_rub;
      *constructor_name = toy.name;
    }
  }
  if (!input.eof()) {
    throw std::runtime_error("Ошибка чтения файла с игрушками.");
  }
  if (!found) {
    throw std::runtime_error("В файле не найдено ни одного конструктора.");
  }
  return max_price;
}

void FileWork::FillTask4File(const std::string& file_name,
                             std::size_t count) {
  std::ofstream output = OpenTextOutput(file_name);
  std::mt19937 engine = CreateRandomEngine();
  std::uniform_int_distribution<int> distribution(-5, 30);

  for (std::size_t index = 0; index < count; ++index) {
    output << distribution(engine) << '\n';
  }
  CheckOutput(output, file_name);
}

long long FileWork::SumValuesEqualToIndex(
    const std::string& file_name) {
  std::ifstream input = OpenTextInput(file_name);
  long long value = 0;
  long long sum = 0;
  std::size_t index = 0;

  while (input >> value) {
    if (value == static_cast<long long>(index)) {
      sum += value;
    }
    ++index;
  }
  if (!input.eof()) {
    throw std::runtime_error("В файле задания 4 обнаружено нецелое значение.");
  }
  return sum;
}

void FileWork::FillTask5File(const std::string& file_name,
                             std::size_t count) {
  std::ofstream output = OpenTextOutput(file_name);
  std::mt19937 engine = CreateRandomEngine();
  std::uniform_int_distribution<int> distribution(-10, 10);

  for (std::size_t index = 0; index < count; ++index) {
    output << distribution(engine);
    output << (index + 1 == count ? '\n' : ' ');
  }
  CheckOutput(output, file_name);
}

long long FileWork::MultiplyMultiples(const std::string& file_name,
                                      int divisor) {
  ValidateDivisor(divisor);
  std::ifstream input = OpenTextInput(file_name);
  long long value = 0;
  long long product = 1;
  bool found = false;

  while (input >> value) {
    if (value % divisor == 0) {
      product = CheckedMultiply(product, value);
      found = true;
    }
  }
  if (!input.eof()) {
    throw std::runtime_error("В файле задания 5 обнаружено нецелое значение.");
  }
  return found ? product : 1;
}

void FileWork::CopyLinesWithoutRussianLetters(
    const std::string& input_name, const std::string& output_name) {
  EnsureDifferentFiles(input_name, output_name);
  std::ifstream input = OpenTextInput(input_name);
  std::ofstream output = OpenTextOutput(output_name);
  std::string line;

  while (std::getline(input, line)) {
    if (!ContainsRussianLetter(line)) {
      output << line << '\n';
    }
  }
  if (!input.eof()) {
    throw std::runtime_error("Ошибка чтения исходного текстового файла.");
  }
  CheckOutput(output, output_name);
}
