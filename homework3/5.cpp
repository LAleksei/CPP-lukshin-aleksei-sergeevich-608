// Ресурс - lab-printer, моё расширение: метод Renew(), печатающий renewed <name>, если ресурс захвачен
// При исключении RAII сработал, если в выоде released идёт до error, затем free по cnt==0.

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
 public:
  static int cnt;
  std::string name;
  bool flag;

  explicit PrinterGuard(const std::string& n) : name(n), flag(true) {
    ++cnt;
    std::cout << "acquired " << name << "\n";
  }

  ~PrinterGuard() {
    if (flag) {
      flag = false;
      --cnt;
      std::cout << "released " << name << "\n";
    }
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void Use() {
    if (flag) {
      std::cout << "using " << name << "\n";
    }
  }

  void Renew() {
    if (flag) {
      std::cout << "renewed " << name << "\n";
    }
  }
};

int PrinterGuard::cnt = 0;

int main() {
  // Сценарий 1
  {
    PrinterGuard guard("lab-printer");
    guard.Use();
  }
  if (PrinterGuard::cnt == 0) {
    std::cout << "free\n";
  } else {
    std::cout << "busy\n";
  }

  // Сценарий 2
  try {
    PrinterGuard guard("lab-printer");
    throw std::runtime_error("simulated failure");
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << "\n";
  }
  if (PrinterGuard::cnt == 0) {
    std::cout << "free\n";
  } else {
    std::cout << "busy\n";
  }

  {
    PrinterGuard guard("lab-printer");
    guard.Use();
    guard.Renew();
  }

  return 0;
}
