//команда best выводит максимальный балл в журнале, если он не пуст, иначе бросает StateError

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class LabError : public std::exception {
 public:
  explicit LabError(const std::string& msg) : msg_(msg) {}

  const char* what() const noexcept override { return msg_.c_str(); }

 private:
  std::string msg_;
};

class ParseError : public LabError {
 public:
  explicit ParseError(const std::string& msg) : LabError(msg) {}
};

class RangeError : public LabError {
 public:
  explicit RangeError(const std::string& msg) : LabError(msg) {}
};

class StateError : public LabError {
 public:
  explicit StateError(const std::string& msg) : LabError(msg) {}
};

class IdError : public LabError {
 public:
  explicit IdError(const std::string& msg) : LabError(msg) {}
};

struct Record {
  int id;
  int score;
};

int ToInt(const std::string& str) {
  size_t pos = 0;
  int val = 0;
  try {
    val = std::stoi(str, &pos);
  } catch (...) {
    throw ParseError("not a number");
  }
  if (pos != str.size()) {
    throw ParseError("not a number");
  }
  return val;
}

void Add(std::vector<Record>& journal, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError("score out of range");
  }
  for (int i = 0; i < static_cast<int>(journal.size()); i++) {
    if (journal[i].id == id) {
      throw IdError("duplicate id");
    }
  }
  Record rec;
  rec.id = id;
  rec.score = score;
  journal.push_back(rec);
}

void Undo(std::vector<Record>& journal) {
  if (journal.size() == 0) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void List(std::vector<Record>& journal) {
  if (journal.size() == 0) {
    std::cout << "(empty)\n";
    return;
  }
  for (int i = 0; i < static_cast<int>(journal.size()); i++) {
    std::cout << journal[i].id << ":" << journal[i].score << " ";
  }
  std::cout << "\n";
}

void Best(std::vector<Record>& journal) {
  if (journal.size() == 0) {
    throw StateError("journal is empty");
  }
  int best = journal[0].score;
  for (int i = 1; i < static_cast<int>(journal.size()); i++) {
    if (journal[i].score > best) {
      best = journal[i].score;
    }
  }
  std::cout << "best: " << best << "\n";
}

int main() {
  std::vector<Record> journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream ss(line);
    std::string cmd;
    if (!(ss >> cmd)) {
      continue;
    }
    if (cmd == "stop") {
      break;
    }

    try {
      if (cmd == "add") {
        std::string id_str, score_str;
        if (!(ss >> id_str) || !(ss >> score_str)) {
          throw ParseError("not enough arguments");
        }
        int id = ToInt(id_str);
        int score = ToInt(score_str);
        Add(journal, id, score);
      } else if (cmd == "undo") {
        Undo(journal);
      } else if (cmd == "list") {
        List(journal);
      } else if (cmd == "best") {
        Best(journal);
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }

  return 0;
}
