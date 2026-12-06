// Моделируемый нами ресурс: захват принтера (пиратство какое-то)
// Своё расширение: переименовывается методом Rename ресурс
// Откдуа видно что сработал RAII: в main написан тестовый пример, который моделирует нормальное поведение (в локальной области видимости в самом начале) и аварийная работа после, в ней ресурс освобождается до error
#include <iostream>
#include <string>
#include <exception>
#include <stdexcept>

class Error : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

class PrinterGuard {
  std::string name_;
  inline static int count_active_ = 0;

public:
  PrinterGuard(const std::string& name) : name_(name) {
    ++count_active_;
    std::cout << "acquired " << name_ << "\n";
  }

  ~PrinterGuard() {
    --count_active_;
    std::cout << "released " << name_ << "\n";
  }

  PrinterGuard(const PrinterGuard&) = delete;

  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void Use() const {
    std::cout << "using " << name_ << "\n";
  }

  void Rename(const std::string& new_name) {
    name_ = new_name;
  }

  static bool IsFree() {
    return count_active_ == 0;
  }
};

int main() {
  {
    PrinterGuard printer("lab-printer");
    printer.Use();
  }

  if (PrinterGuard::IsFree()) {
    std::cout << "free" << "\n";
  }

  try {
    {
      PrinterGuard printer("lab-printer");
      throw Error("simulated failure");
    }
  } catch (const Error& e) {
    std::cout << "error: " << e.what() << "\n";
  }

  if (PrinterGuard::IsFree()) {
    std::cout << "free" << "\n";
  }
  return 0;
}
