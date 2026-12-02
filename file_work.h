#ifndef LAB5_VARIANT6_FILE_WORK_H_
#define LAB5_VARIANT6_FILE_WORK_H_

#include <cstddef>
#include <string>
#include <vector>

class FileWork {
 public:
  struct Toy {
    char name[64];
    double price_rub;
    int min_age;
    int max_age;
  };

  static void FillTask1File(const std::string& file_name,
                            std::size_t count);
  static std::vector<int> CopyMultiples(const std::string& input_name,
                                        const std::string& output_name,
                                        int divisor);

  static void FillTask2File(const std::string& file_name,
                            std::size_t count);
  static std::vector<int> ReplaceColumnsWithMinimumSumColumn(
      const std::string& file_name, std::size_t matrix_size);

  static void FillTask3File(const std::string& file_name,
                            std::size_t count);
  static double FindMostExpensiveConstructor(
      const std::string& file_name, std::string* constructor_name);

  static void FillTask4File(const std::string& file_name,
                            std::size_t count);
  static long long SumValuesEqualToIndex(const std::string& file_name);

  static void FillTask5File(const std::string& file_name,
                            std::size_t count);
  static long long MultiplyMultiples(const std::string& file_name,
                                     int divisor);

  static void CopyLinesWithoutRussianLetters(
      const std::string& input_name, const std::string& output_name);
};

#endif  // LAB5_VARIANT6_FILE_WORK_H_
