#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "file_work.h"

namespace {

int ReadInt(const std::string& prompt) {
  int value = 0;
  while (true) {
    std::cout << prompt;
    if (std::cin >> value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    if (std::cin.eof()) {
      throw std::runtime_error("Ввод завершён.");
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Ошибка: введите целое число.\n";
  }
}

std::size_t ReadPositiveSize(const std::string& prompt) {
  while (true) {
    const int value = ReadInt(prompt);
    if (value > 0) {
      return static_cast<std::size_t>(value);
    }
    std::cout << "Число должно быть больше нуля.\n";
  }
}

std::string ReadFileName(const std::string& prompt) {
  std::string file_name;
  std::cout << prompt;
  std::getline(std::cin, file_name);
  if (file_name.empty()) {
    throw std::invalid_argument("Имя файла не должно быть пустым.");
  }
  return file_name;
}

void PrintValues(const std::vector<int>& values) {
  if (values.empty()) {
    std::cout << "Подходящих элементов нет.\n";
    return;
  }
  for (int value : values) {
    std::cout << value << ' ';
  }
  std::cout << '\n';
}

void PrintMatrix(const std::vector<int>& matrix, std::size_t size) {
  for (std::size_t row = 0; row < size; ++row) {
    for (std::size_t column = 0; column < size; ++column) {
      std::cout << matrix[row * size + column] << '\t';
    }
    std::cout << '\n';
  }
}

void RunTask1() {
  const std::string input_name = ReadFileName("Имя исходного бинарного файла: ");
  const std::string output_name = ReadFileName("Имя результирующего файла: ");
  const std::size_t count = ReadPositiveSize("Количество случайных чисел: ");
  const int divisor = ReadInt("Введите k (не 0): ");
  FileWork::FillTask1File(input_name, count);
  const std::vector<int> result =
      FileWork::CopyMultiples(input_name, output_name, divisor);
  std::cout << "Числа, кратные k: ";
  PrintValues(result);
  std::cout << "Результат записан в " << output_name << '\n';
}

void RunTask2() {
  const std::string file_name = ReadFileName("Имя бинарного файла: ");
  const std::size_t count = ReadPositiveSize("Количество чисел в файле: ");
  const std::size_t size = ReadPositiveSize("Размер матрицы n: ");
  FileWork::FillTask2File(file_name, count);
  const std::vector<int> matrix =
      FileWork::ReplaceColumnsWithMinimumSumColumn(file_name, size);
  std::cout << "Матрица после замены всех столбцов:\n";
  PrintMatrix(matrix, size);
}

void RunTask3() {
  const std::string file_name = ReadFileName("Имя бинарного файла: ");
  const std::size_t count = ReadPositiveSize("Количество игрушек: ");
  FileWork::FillTask3File(file_name, count);
  std::string name;
  const double price =
      FileWork::FindMostExpensiveConstructor(file_name, &name);
  std::cout << "Самый дорогой конструктор: " << name
            << "\nСтоимость: " << price << " руб.\n";
}

void RunTask4() {
  const std::string file_name = ReadFileName("Имя текстового файла: ");
  const std::size_t count = ReadPositiveSize("Количество чисел: ");
  FileWork::FillTask4File(file_name, count);
  std::cout << "Сумма элементов, равных своему индексу: "
            << FileWork::SumValuesEqualToIndex(file_name) << '\n';
  std::cout << "Индексация начинается с нуля.\n";
}

void RunTask5() {
  const std::string file_name = ReadFileName("Имя текстового файла: ");
  const std::size_t count = ReadPositiveSize("Количество чисел: ");
  const int divisor = ReadInt("Введите k (не 0): ");
  FileWork::FillTask5File(file_name, count);
  std::cout << "Произведение чисел, кратных k: "
            << FileWork::MultiplyMultiples(file_name, divisor) << '\n';
}

void RunTask6() {
  const std::string input_name =
      ReadFileName("Имя исходного текстового файла: ");
  const std::string output_name =
      ReadFileName("Имя файла для результата: ");
  FileWork::CopyLinesWithoutRussianLetters(input_name, output_name);
  std::cout << "Строки без русских букв записаны в "
            << output_name << '\n';
}

void PrintMenu() {
  std::cout << "\n===== Лабораторная работа №5, вариант 6 =====\n"
            << "1. Бинарный файл: записать числа, кратные k\n"
            << "2. Матрица: заменить столбцы столбцом с минимальной суммой\n"
            << "3. Структуры: найти самый дорогой конструктор\n"
            << "4. Текстовый файл: сумма чисел, равных индексу\n"
            << "5. Текстовый файл: произведение чисел, кратных k\n"
            << "6. Текст: строки без русских букв\n"
            << "0. Выход\n";
}

}  // namespace

int main() {
  while (true) {
    PrintMenu();
    const int choice = ReadInt("Выберите пункт: ");
    if (choice == 0) {
      std::cout << "Работа завершена.\n";
      return 0;
    }

    try {
      switch (choice) {
        case 1:
          RunTask1();
          break;
        case 2:
          RunTask2();
          break;
        case 3:
          RunTask3();
          break;
        case 4:
          RunTask4();
          break;
        case 5:
          RunTask5();
          break;
        case 6:
          RunTask6();
          break;
        default:
          std::cout << "Нет такого пункта меню.\n";
          break;
      }
    } catch (const std::exception& error) {
      std::cerr << "Ошибка: " << error.what() << '\n';
    }
  }
}
