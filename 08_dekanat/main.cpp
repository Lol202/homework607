// Своя команда: urgent
// Оставляет только заявки, у которых priority строго выше среднего
// приоритета по текущему списку. Среднее считается заранее, а предикат
// это лямбда, которая захватывает его по значению. Пустой список не трогает.
//
//   add 1 1 5
//   add 2 2 8
//   add 3 1 3
//   urgent        (среднее 5.33)
//   print   ->  2:2:8

#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id = 0;
  int course = 0;
  int priority = 0;
};

using Rule = std::function<bool(const Request&)>;

// именованный функтор: заявка с нужного курса
struct FromCourse {
  int course;
  bool operator()(const Request& r) const { return r.course == course; }
};

// общее "оставить то, что подходит под правило"
void Keep(std::vector<Request>& list, Rule rule) {
  std::erase_if(list, [&rule](const Request& r) { return !rule(r); });
}

void Print(const std::vector<Request>& list) {
  if (list.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  bool first = true;
  for (const Request& r : list) {
    if (!first) std::cout << ' ';
    first = false;
    std::cout << r.id << ':' << r.course << ':' << r.priority;
  }
  std::cout << '\n';
}

int main() {
  std::vector<Request> list;

  auto higher_first = [](const Request& a, const Request& b) {
    return a.priority > b.priority;
  };

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string cmd;
    if (!(in >> cmd)) continue;
    if (cmd == "quit") break;

    bool ok = true;
    if (cmd == "add") {
      Request r;
      ok = static_cast<bool>(in >> r.id >> r.course >> r.priority);
      if (ok) list.push_back(r);
    } else if (cmd == "print") {
      Print(list);
    } else if (cmd == "filter_course") {
      int c;
      ok = static_cast<bool>(in >> c);
      if (ok) Keep(list, FromCourse{c});
    } else if (cmd == "sort_priority") {
      std::stable_sort(list.begin(), list.end(), higher_first);
    } else if (cmd == "urgent") {
      if (!list.empty()) {
        double sum = std::accumulate(
            list.begin(), list.end(), 0.0,
            [](double acc, const Request& r) { return acc + r.priority; });
        double avg = sum / list.size();
        Keep(list, [avg](const Request& r) { return r.priority > avg; });
      }
    } else {
      ok = false;
    }

    if (!ok) std::cout << "error\n";
  }
  return 0;
}
