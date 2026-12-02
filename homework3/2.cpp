// concepts: Printable (тип можно вывести через ostream) и Comparable (тип можно сравнить через ==)
// Пример некомпилирующего Pair: Pair<std::vector<int>, int>
// Частичная специализация Pair<T, T> с методом SwapParts(), меняющем местами first и second

#include <concepts>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
concept Printable = requires(std::ostream& os, T x) {
  os << x;
};

template <typename T>
concept Comparable = requires(T a, T b) {
  a == b;
};

template <typename A, typename B>
  requires Printable<A> && Printable<B> && Comparable<A> && Comparable<B>
class Pair {
 public:
  A first;
  B second;

  Pair(const A& a, const B& b) : first(a), second(b) {}

  bool operator==(const Pair& p) const {
    return first == p.first && second == p.second;
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    os << "(" << p.first << ", " << p.second << ")";
    return os;
  }
};

template <typename T>
  requires Printable<T> && Comparable<T>
class Pair<T, T> {
 public:
  T first;
  T second;

  Pair(const T& a, const T& b) : first(a), second(b) {}

  bool operator==(const Pair& p) const {
    return first == p.first && second == p.second;
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    os << "(" << p.first << ", " << p.second << ")";
    return os;
  }

  void SwapParts() {
    T temp = first;
    first = second;
    second = temp;
  }
};

template <typename A, typename B>
void Put(std::vector<Pair<A, B>>& journal, std::istringstream& ss) {
  A a;
  B b;
  if (!(ss >> a >> b)) {
    std::cout << "error\n";
    return;
  }
  journal.push_back(Pair<A, B>(a, b));
}

template <typename A, typename B>
void Print(std::vector<Pair<A, B>>& journal) {
  for (int i = 0; i < static_cast<int>(journal.size()); i++) {
    std::cout << journal[i] << " ";
  }
  std::cout << "\n";
}

void Find(std::vector<Pair<std::string, int>>& room,
              std::istringstream& ss) {
  std::string name;
  ss >> name;
  for (int i = 0; i < static_cast<int>(room.size()); i++) {
    if (room[i].first == name) {
      std::cout << room[i] << "\n";
      return;
    }
  }
  std::cout << "error\n";
}

template <typename A, typename B>
void Compare(std::vector<Pair<A, B>>& journal, std::istringstream& ss) {
  int a, b;
  if (!(ss >> a >> b)) {
    std::cout << "error\n";
    return;
  }
  if (a < 0 || b < 0 || a >= static_cast<int>(journal.size()) ||
      b >= static_cast<int>(journal.size())) {
    std::cout << "error\n";
  } else if (journal[a] == journal[b]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream ss(line);
    std::string cmd;
    ss >> cmd;
    std::string journal;

    if (cmd == "quit") {
      break;
    } else if (cmd == "put") {
      ss >> journal;
      if (journal == "room") {
        Put(room, ss);
      } else if (journal == "course") {
        Put(course, ss);
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "print") {
      ss >> journal;
      if (journal == "room") {
        Print(room);
      } else if (journal == "course") {
        Print(course);
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "find") {
      ss >> journal;
      if (journal == "room") {
        Find(room, ss);
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "eq") {
      ss >> journal;
      if (journal == "room") {
        Compare(room, ss);
      } else if (journal == "course") {
        Compare(course, ss);
      } else {
        std::cout << "error\n";
      }
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
