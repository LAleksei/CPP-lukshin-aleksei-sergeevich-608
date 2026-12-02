// Своя команда filter_min k - оставляет только заявки с priority >= k, она реализована через лямбду с захватом [k]

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  int c_;
  explicit IsCourse(int c) : c_(c) {}
  bool operator()(const Request& req) const { return req.course == c_; }
};

void Filter(std::vector<Request>& reqs, std::function<bool(const Request&)> pred) {
  std::vector<Request> res;
  for (int i = 0; i < static_cast<int>(reqs.size()); i++) {
    if (pred(reqs[i])) {
      res.push_back(reqs[i]);
    }
  }
  reqs = res;
}

void Print(std::vector<Request>& reqs) {
  if (reqs.size() == 0) {
    std::cout << "(empty)\n";
    return;
  }
  for (int i = 0; i < static_cast<int>(reqs.size()); i++) {
    std::cout << reqs[i].id << ":" << reqs[i].course << ":" << reqs[i].priority << " ";
  }
  std::cout << "\n";
}

int main() {
  std::vector<Request> reqs;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if (cmd == "quit") {
      break;
    } else if (cmd == "add") {
      Request req;
      ss >> req.id >> req.course >> req.priority;
      reqs.push_back(req);
    } else if (cmd == "print") {
      Print(reqs);
    } else if (cmd == "filter_course") {
      int c;
      ss >> c;
      Filter(reqs, IsCourse(c));
    } else if (cmd == "filter_min") {
      int k;
      ss >> k;
      Filter(reqs, [k](const Request& req) { return req.priority >= k; });
    } else if (cmd == "sort_priority") {
      std::sort(reqs.begin(), reqs.end(), [](const Request& req1, const Request& req2) {
        return req1.priority > req2.priority;
      });
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
