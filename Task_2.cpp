// 1. Concept минимальный - треование к возможности вывода и возможности сравнения.
// Тип, который не позволит скомпилироваться Pair - std::vector<int>: нельзя вывести
// 2. Свой метод: изменение элемента second. Позволяет например изменить расписание или переназначить студенту аудиторию, или изменить оценку за предмет (если в журнале хранить успеваемость парой <string, int>), индекс ведётся с 0
// 3. Журналы заводим под номер пары и предмет, стоящий в расписании course <int, string>, а также под предмет и оценку за него (например средний балл потока) grade <string, double>, команды к ним аналогичны приведённым в примерах к дз, плюс change_second
// Номер пары от 1 до 7, иначе кинет исключение, оценка в интервале от 0 до 10, иначе тоже исключение
// Неизвестные команды кидаем в исключения
// Предметов немного: Math, Physics, C++, иначе ошибка
#include <iostream>
#include <concepts>
#include <vector>
#include <string>
#include <stdexcept>
#include <exception>
#include <sstream>

class Error : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

template <typename T>
concept CanCompare = requires(const T& first, const T& second) {
  first == second;
};

template <typename T>
concept CanPrint = requires(std::ostream& os, const T& something) {
  os << something;
};

template <typename T, typename U>
requires CanCompare<T> && CanPrint<T> && CanCompare<U> && CanPrint<U>
class Pair {
 public:
  T first_;
  U second_;

  Pair(const T& first, const U& second) : first_(first), second_(second) {}

  bool operator==(const Pair& other) const {
    return first_ == other.first_ && second_ == other.second_;
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& pair) {
    os << "(" << pair.first_ << ", " << pair.second_ << ")";
    return os;
  }

  void ChangeSecond(const U& new_second) {
    second_  = new_second;
    std::cout << "ok" << "\n";
  }
};

template<typename T>
void Comparator(const std::vector<T>& journal, int first, int second) {
  int size = static_cast<int>(journal.size());
  if (first < 0 || first >= size || second < 0 || second >= size) {
    throw Error("invalid arguments");
  }

  if (journal[first] == journal[second]) {
    std::cout << "equal" << "\n";
  } else {
    std::cout << "not equal" << "\n";
  }
}

template<typename T>
void ReadingChecker(std::stringstream& ss, T& value) {
  if (!(ss >> value)) {
    throw Error("invalid command");
  }
}

void Checker(std::stringstream& ss) {
  std::string extra;
  if (ss >> extra) {
    throw Error("too many arguments");
  }
}

void NameChecker(const std::string& name) {
  if (name != "course" && name != "grade") {
    throw Error("unknown journal");
  }
}

void SubjectChecker(const std::string& subject) {
  if (subject != "Math" && subject != "Physics" && subject != "C++") {
    throw Error("invalid subject");
  }
}

void NumberChecker(const int& number) {
  if (number < 1 || number > 7) {
    throw Error("invalid number");
  }
}

void GradeChecker(const double& grade) {
  if (grade < 0 || grade > 10) {
    throw Error("invalid grade");
  }
}


template <typename T>
void Print(const std::vector<T>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)" << "\n";
    return;
  }

  for (int i = 0; i < static_cast<int>(journal.size()); ++i) {
    if (i > 0) {
      std::cout << " ";
    }

    std::cout << journal[i];
  }
  std::cout << "\n";
}

int main() {
  std::vector<Pair<int, std::string>> course;
  std::vector<Pair<std::string, double>> grade;

  std::string line;
  std::string command;
  std::string journal;

  while (std::getline(std::cin, line)) {
    std::stringstream ss(line);

    if (!(ss >> command)) {
      continue;
    }

    try {
      if (command == "put") {
        ReadingChecker(ss, journal);
        NameChecker(journal);

        if (journal == "course") {
          int number;
          std::string subject;
          ReadingChecker(ss, number);
          ReadingChecker(ss, subject);
          Checker(ss);
          NumberChecker(number);
          SubjectChecker(subject);

          course.push_back(Pair<int, std::string>(number, subject));
        } else {
          std::string subject;
          double score;
          ReadingChecker(ss, subject);
          ReadingChecker(ss, score);
          Checker(ss);
          SubjectChecker(subject);
          GradeChecker(score);

          grade.push_back(Pair<std::string, double>(subject, score));
        }
      } else if (command == "print") {
        ReadingChecker(ss, journal);
        Checker(ss);
        NameChecker(journal);
        if (journal == "course") {
          Print(course);
        } else {
          Print(grade);
        }
      } else if (command == "find") {
        std::string name;
        ReadingChecker(ss, journal);
        ReadingChecker(ss, name);
        Checker(ss);
        NameChecker(journal);

        if (journal != "grade") {
          throw Error("find is possible only for grades");
        }

        int idx = -1;
        for (int i = 0; i < static_cast<int>(grade.size()); ++i) {
          if (grade[i].first_ == name) {
            idx = i;
            break;
          }
        }

        if (idx == -1) {
          throw Error("didnt find");
        }

        std::cout << grade[idx] << "\n";

      } else if (command == "eq") {
        int first;
        int second;
        ReadingChecker(ss, journal);
        ReadingChecker(ss, first);
        ReadingChecker(ss, second);
        Checker(ss);
        NameChecker(journal);

        if (journal ==  "course") {
          Comparator(course, first, second);
        } else {
          Comparator(grade, first, second);
        }
      } else if (command == "change") {
        int idx;
        ReadingChecker(ss, journal);
        NameChecker(journal);

        if (journal == "course") {
          std::string subject;
          ReadingChecker(ss, idx);
          ReadingChecker(ss, subject);
          Checker(ss);
          if (idx < 0 || idx >= static_cast<int>(course.size())) {
            throw Error("invalid index");
          }
          SubjectChecker(subject);
          course[idx].ChangeSecond(subject);
        } else {
          double new_score;
          ReadingChecker(ss, idx);
          ReadingChecker(ss, new_score);
          Checker(ss);
          if (idx < 0 || idx >= static_cast<int>(grade.size())) {
            throw Error("invalid index");
          }
          GradeChecker(new_score);
          grade[idx].ChangeSecond(new_score);
        }
      } else if (command == "quit") {
        Checker(ss);
        break;
      } else {
        throw Error("unknown command");
      }
    } catch (const Error& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
  return 0;
}
