// Своя (не игра) команда: средний балл за сдачу всех лаб, при пустом журнале кидаем StateError, точность до сотых
#include <exception>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

class LabError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class ParseError : public LabError {
 public:
  using LabError::LabError;
};

class RangeError : public LabError {
 public:
  RangeError() : LabError("score out of range") {}
};

class StateError : public LabError {
 public:
  StateError() : LabError("thank you user! but our operation is in another journal") {}
};

struct Lab {
  int id;
  int score;
};

class LabJournal {
 private:
  std::vector<Lab> journal_;
  double sum_ = 0;

 public:
  LabJournal() = default;

  void Add(std::stringstream& ss) {
    int id;
    int score;
    std::string checker;

    if (!(ss >> id >> score)) {
      throw ParseError("not enough arguments");
    }

    if (ss >> checker) {
      throw ParseError("too much arguments");
    }

    if (score < 0 || score > 10) {
      throw RangeError();
    }

    journal_.push_back({id, score});
    sum_ += score;
  }

  void List(std::stringstream& ss) {
    std::string checker;

    if (ss >> checker) {
      throw ParseError("unknown command");
    }

    if (journal_.empty()) {
      std::cout << "(empty)" << "\n";
      return;
    }

    for (int i = 0; i < static_cast<int>(journal_.size()); ++i) {

      if (i > 0) {
        std::cout << " ";
      }
      std::cout << journal_[i].id << ":" << journal_[i].score;
    }
    std::cout << "\n";
  }

  void Undo(std::stringstream& ss) {
    std::string checker;

    if (ss >> checker) {
      throw ParseError("unknown command");
    }

    if (journal_.empty()) {
      throw StateError();
    }

    sum_ -= journal_.back().score;
    journal_.pop_back();
  }

  void Avg(std::stringstream& ss) {
    std::string checker;

    if (ss >> checker) {
      throw ParseError("unknown command");
    }

    if (journal_.empty()) {
      throw StateError();
    }

    std::cout << std::fixed << std::setprecision(2) << sum_ / static_cast<double>(journal_.size()) << "\n";
  }
};

int main() {
  LabJournal lab_journal;

  std::string line;
  std::string command;

  while (std::getline(std::cin, line)) {
    std::stringstream ss(line);
    ss >> command;
    if (command.empty()) {
      continue;
    }
    try {
      if (command == "add") {
        lab_journal.Add(ss);
      } else if (command == "list") {
        lab_journal.List(ss);
      } else if (command == "undo") {
        lab_journal.Undo(ss);
      } else if (command == "avg") {
        lab_journal.Avg(ss);
      } else if (command == "stop") {
        std::string checker;
        if (ss >> checker) {
          throw ParseError("unknown command");
        }
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
  return 0;
}
