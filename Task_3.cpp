// 1. Copy-and-swap в операторе присваивания копированием (передан по константной ссылке с созданием временной копии и дальнейшим Swap
// 2. Move-and-Swap в операторе присваивания перемещением (передан через &&, создаётся временный объект куда переданы данные для дальнейшего перемещения)
// 3. Move a a оставляет черновик таким, каким он и был до команды
// Можно поддержать неограниченное кол-во черновиков через std::map
//изменены названия с dst/src на destination/source, потому что ну оно из условия нетривиально что это, так попонятнее
#include <iostream>
#include <string>
#include <cstring>
#include <map>
#include <sstream>
#include <stdexcept>
#include <exception>
#include <utility>

class Error : public std::runtime_error {
 public:
    using std::runtime_error::runtime_error;
};

class Draft {
  char* data_;
  size_t size_;
  size_t capacity_;

 public:
  Draft() : data_(nullptr), size_(0), capacity_(0) {}

  ~Draft() {
    delete[] data_;
  }

  Draft(const Draft& other) : data_(nullptr), size_(other.size_), capacity_(other.size_ + 1) {
    if (other.size_ > 0) {
      data_ = new char[capacity_];
      std::memcpy(data_, other.data_, size_);
      data_[size_] = '\0';
    }
  }

  void Swap(Draft& other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    Swap(temp);
    return *this;
  }

  Draft(Draft&& other) : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(Draft&& other) {
    if (this != &other) {
      Draft temp(std::move(other));
      Swap(temp);
    }
    return *this;
  }

  void Append(const std::string& text) {
    size_t text_size = text.size();

    if (text_size == 0) {
      return;
    }

    size_t new_size = size_ + text_size;

    if (new_size + 1 > capacity_) {
      size_t new_capacity = capacity_;

      if (new_capacity == 0) {
        new_capacity = 1;
      }

      while (new_capacity < new_size + 1) {
        new_capacity *= 2;
      }
      char* new_data = new char[new_capacity];

      if (size_ > 0) {
        std::memcpy(new_data, data_, size_);
      }

      std::memcpy(new_data + size_, text.c_str(), text_size);
      new_data[new_size] = '\0';
      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    } else {
      std::memcpy(data_ + size_, text.c_str(), text_size);
      data_[new_size] = '\0';
    }
    size_ = new_size;
  }

  void Clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& os, const Draft& draft) {
    if (draft.size_ == 0) {
      os << "(empty)";
    } else {
      os << draft.data_;
    }
    return os;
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

void DraftChecker(const std::map<std::string, Draft>& drafts, const std::string& name) {
  if (drafts.find(name) == drafts.end()) {
    throw Error("unknown draft");
  }
}

int main() {
  std::map<std::string, Draft> drafts;

  std::string line;
  std::string command;

  while (std::getline(std::cin, line)) {
    std::stringstream ss(line);
    if (!(ss >> command)) {
      continue;
    }
    try {
      if (command == "new") {
        std::string name;
        ReadingChecker(ss, name);
        Checker(ss);
        drafts[name].Clear();
      } else if (command == "append") {
        std::string name;
        std::string text;

        ReadingChecker(ss, name);
        ReadingChecker(ss, text);
        Checker(ss);
        DraftChecker(drafts, name);

        drafts[name].Append(text);
      } else if (command == "copy") {
        std::string destination;
        std::string source;

        ReadingChecker(ss, destination);
        ReadingChecker(ss, source);
        Checker(ss);
        DraftChecker(drafts, destination);
        DraftChecker(drafts, source);

        drafts[destination] = drafts[source];
      } else if (command == "move") {
        std::string destination;
        std::string source;

        ReadingChecker(ss, destination);
        ReadingChecker(ss, source);
        Checker(ss);
        DraftChecker(drafts, destination);
        DraftChecker(drafts, source);

        drafts[destination] = std::move(drafts[source]);
      } else if (command == "show") {
        std::string name;
        ReadingChecker(ss, name);
        Checker(ss);
        DraftChecker(drafts, name);

        std::cout << drafts[name] << "\n";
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
