// Copy-and-swap: в operator=(const Draft&) создаём копию в temp, потом меняемся с ней местами Swap, старые данные *this удалит деструктор
// Move-and-swap: в operator=(Draft&&) создаём temp перемещением из dr, потом Swap, старые данные *this удалит деструктор
// move a a: оставляет содержимое как было: это происходит само: temp забирает данные a, a становится пустым, Swap возвращает данные обратно,
// temp уничтожается пустым. В результате a с прежним текстом.

#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

class Draft {
 public:
  char* data;
  size_t size;
  size_t capacity;

  Draft() {
    data = nullptr;
    size = 0;
    capacity = 0;
  }

  ~Draft() {
    delete[] data;
  }

  Draft(const Draft& dr) {
    data = nullptr;
    size = 0;
    capacity = 0;
    if (dr.size > 0) {
      data = new char[dr.size];
      for (size_t i = 0; i < dr.size; i++) {
        data[i] = dr.data[i];
      }
      size = dr.size;
      capacity = dr.size;
    }
  }

  Draft(Draft&& dr) noexcept {
    data = dr.data;
    size = dr.size;
    capacity = dr.capacity;
    dr.data = nullptr;
    dr.size = 0;
    dr.capacity = 0;
  }

  Draft& operator=(const Draft& dr) {
    Draft temp(dr);
    Swap(temp);
    return *this;
  }

  Draft& operator=(Draft&& dr) noexcept {
    Draft temp(std::move(dr));
    Swap(temp);
    return *this;
  }

  void Swap(Draft& dr) noexcept {
    char* temp_d = data;
    data = dr.data;
    dr.data = temp_d;

    size_t temp_s = size;
    size = dr.size;
    dr.size = temp_s;

    size_t temp_c = capacity;
    capacity = dr.capacity;
    dr.capacity = temp_c;
  }

  void Append(const char* s) {
    size_t s_size = strlen(s);
    if (size + s_size > capacity) {
      size_t new_c = capacity;
      if (new_c == 0) {
        new_c = 1;
      }
      while (new_c < size + s_size) {
        new_c *= 2;
      }
      char* new_d = new char[new_c];
      for (size_t i = 0; i < size; i++) {
        new_d[i] = data[i];
      }
      for (size_t i = 0; i < s_size; i++) {
        new_d[size + i] = s[i];
      }
      delete[] data;
      data = new_d;
      capacity = new_c;
    } else {
      for (size_t i = 0; i < s_size; i++) {
        data[size + i] = s[i];
      }
    }
    size += s_size;
  }

  void Append(const std::string& text) {
    Append(text.c_str());
  }

  void Clear() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
  }

  friend std::ostream& operator<<(std::ostream& os, const Draft& dr) {
    if (dr.size == 0) {
      os << "(empty)";
      return os;
    }
    for (size_t i = 0; i < dr.size; i++) {
      os << dr.data[i];
    }
    return os;
  }
};

Draft* Find(std::vector<std::pair<std::string, Draft>>& drafts,
            const std::string& name) {
  for (size_t i = 0; i < drafts.size(); i++) {
    if (drafts[i].first == name) {
      return &drafts[i].second;
    }
  }
  return nullptr;
}

int main() {
  std::vector<std::pair<std::string, Draft>> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if (cmd == "quit") {
      break;
    } else if (cmd == "new") {
      std::string name;
      ss >> name;
      Draft* name_ptr = Find(drafts, name);
      if (name_ptr == nullptr) {
        drafts.push_back(std::make_pair(name, Draft()));
      } else {
        name_ptr->Clear();
      }
    } else if (cmd == "append") {
      std::string name;
      std::string text;
      ss >> name >> text;
      Draft* name_ptr = Find(drafts, name);
      if (name_ptr != nullptr) {
        name_ptr->Append(text);
      }
    } else if (cmd == "copy") {
      std::string dst;
      std::string src;
      ss >> dst >> src;
      Draft* dst_ptr = Find(drafts, dst);
      Draft* src_ptr = Find(drafts, src);
      if (dst_ptr != nullptr && src_ptr != nullptr) {
        *dst_ptr = *src_ptr;
      }
    } else if (cmd == "move") {
      std::string dst;
      std::string src;
      ss >> dst >> src;
      Draft* dst_ptr = Find(drafts, dst);
      Draft* src_ptr = Find(drafts, src);
      if (dst_ptr != nullptr && src_ptr != nullptr) {
        *dst_ptr = std::move(*src_ptr);
      }
    } else if (cmd == "show") {
      std::string name;
      ss >> name;
      Draft* name_ptr = Find(drafts, name);
      if (name_ptr != nullptr) {
        std::cout << *name_ptr << "\n";
      }
    }
  }

  return 0;
}
