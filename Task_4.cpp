// Своя (и снова не игра) команда: просто фильтрация заявок: остаются только те, которые не меньше заданного priority_limit
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <exception>
#include <algorithm>
#include <functional>

class Error : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

struct Request {
  int id;
  int course;
  int priority;
};

struct IsCourse {
  int course;

  bool operator()(const Request& request) const {
    return request.course == course;
  }
};

template <typename T>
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

void ApplyFilter(std::vector<Request>& requests, const std::function<bool(const Request&)>& predicate) {
  requests.erase(std::remove_if(requests.begin(), requests.end(), [&predicate](const Request& request) {
        return !predicate(request);
      }), requests.end());
}

void Print(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)" << "\n";
    return;
  }

  for (int i = 0; i < static_cast<int>(requests.size()); ++i) {
    if (i > 0) {
      std::cout << " ";
    }
    std::cout << requests[i].id << ":" << requests[i].course << ":" << requests[i].priority;
  }
  std::cout << "\n";
}

int main() {
  std::vector<Request> requests;

  std::string line;
  std::string command;

  while (std::getline(std::cin, line)) {
    std::stringstream ss(line);

    if (!(ss >> command)) {
      continue;
    }
    
    try {
      if (command == "add") {
        int id;
        int course;
        int priority;
        ReadingChecker(ss, id);
        ReadingChecker(ss, course);
        ReadingChecker(ss, priority);
        Checker(ss);
        
        requests.push_back({id, course, priority});
      } else if (command == "print") {
        Checker(ss);
        
        Print(requests);
      } else if (command == "filter_course") {
        int course;
        ReadingChecker(ss, course);
        Checker(ss);
        
        ApplyFilter(requests, IsCourse{course});
      } else if (command == "sort_priority") {
        Checker(ss);
        
        std::sort(requests.begin(), requests.end(), [](const Request& first, const Request& second) {
            return first.priority > second.priority;
          });
      } else if (command == "filter_priority") {
        int priority_limit;
        ReadingChecker(ss, priority_limit);
        Checker(ss);
        
        ApplyFilter(requests, [priority_limit](const Request& request) {
            return request.priority >= priority_limit;
          });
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
