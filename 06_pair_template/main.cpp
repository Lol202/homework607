// Ограничения.
// Написан concept Showable<T>: выражение std::cout << x для const T& должно
// компилироваться и давать снова поток (convertible_to<std::ostream&>).
// Шаблон Pair требует Showable от обоих параметров.
// Для operator== стоит requires с std::equality_comparable<A> и <B>,
// для operator< (см. ниже) requires std::totally_ordered<A> и <B>.
//
// Пример, на котором Pair не соберётся: Pair<std::vector<int>, int>,
// у вектора нет operator<<. А Pair<int, Room>, где struct Room { int n; }
// без своего operator<<, упадёт на том же самом.
//
// Своё дополнение: шаблонный operator< для Pair (сравнение сначала по first,
// при равенстве по second). На нём сделана команда sort room / sort course,
// она упорядочивает журнал через std::sort и сразу печатает его.
//   put room Petrov 113
//   put room Ivanov 239
//   sort room   ->  (Ivanov, 239) (Petrov, 113)

#include <algorithm>
#include <concepts>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

template <class T>
concept Showable = requires(std::ostream& os, const T& x) {
  { os << x } -> std::convertible_to<std::ostream&>;
};

template <class A, class B>
  requires Showable<A> && Showable<B>
struct Pair {
  A first;
  B second;

  Pair(A f, B s) : first(std::move(f)), second(std::move(s)) {}

  friend bool operator==(const Pair& l, const Pair& r)
    requires std::equality_comparable<A> && std::equality_comparable<B>
  {
    return l.first == r.first && l.second == r.second;
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    os << "(" << p.first << ", " << p.second << ")";
    return os;
  }
};

template <class A, class B>
  requires std::totally_ordered<A> && std::totally_ordered<B>
bool operator<(const Pair<A, B>& l, const Pair<A, B>& r) {
  if (l.first == r.first) {
    return l.second < r.second;
  }
  return l.first < r.first;
}

// один журнал пар, команды для room и course обрабатывает одинаково
template <class A, class B>
class Log {
 public:
  bool Handle(const std::string& cmd, std::istream& in) {
    if (cmd == "put") {
      A a;
      B b;
      if (!(in >> a >> b)) return false;
      items_.emplace_back(a, b);
      return true;
    }
    if (cmd == "print") {
      Print();
      return true;
    }
    if (cmd == "find") {
      A key;
      if (!(in >> key)) return false;
      auto it =
          std::find_if(items_.begin(), items_.end(),
                       [&](const Pair<A, B>& p) { return p.first == key; });
      if (it == items_.end()) return false;
      std::cout << *it << "\n";
      return true;
    }
    if (cmd == "eq") {
      int i = -1, j = -1;
      if (!(in >> i >> j) || !Valid(i) || !Valid(j)) return false;
      if (items_[i] == items_[j]) {
        std::cout << "equal\n";
      } else {
        std::cout << "not equal\n";
      }
      return true;
    }
    if (cmd == "sort") {
      std::sort(items_.begin(), items_.end());
      Print();
      return true;
    }
    return false;
  }

 private:
  bool Valid(int i) const { return i >= 0 && i < (int)items_.size(); }

  void Print() const {
    for (size_t k = 0; k < items_.size(); ++k) {
      std::cout << (k ? " " : "") << items_[k];
    }
    std::cout << "\n";
  }

  std::vector<Pair<A, B>> items_;
};

int main() {
  Log<std::string, int> room;
  Log<int, std::string> course;

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string cmd, target;
    in >> cmd;
    if (cmd == "quit") break;
    in >> target;

    bool ok = false;
    if (target == "room") {
      ok = room.Handle(cmd, in);
    } else if (target == "course") {
      ok = course.Handle(cmd, in);
    }
    if (!ok) std::cout << "error\n";
  }
  return 0;
}
