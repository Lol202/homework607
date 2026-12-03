// copy-and-swap в operator=(const Draft&): делается локальная копия copy,
// и *this меняется с ней через swap(*this, copy). Старые данные уничтожит
// деструктор copy.
//
// move-and-swap в operator=(Draft&&): содержимое other сначала уезжает во
// временный tmp (move-конструктор), other остаётся пустым, потом
// swap(*this, tmp), и прежний буфер *this умирает вместе с tmp.
//
// move a a: черновик становится пустым. Это выбрано сознательно, т.к. после
// move от объекта и так ждут пустоты, и пусть a ведёт себя одинаково, даже
// если сам себе источник. В коде это отдельная проверка this == &other.
// Потом append a text начинает текст заново.
// copy a a ничего не меняет (копия снимается раньше обмена).
//
// Дополнительно есть команды clear name и len name (сколько символов).

#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>

class Draft {
 public:
  Draft() {}

  Draft(const Draft& other) {
    if (other.size > 0) {
      Reserve(other.size);
      std::memcpy(data, other.data, other.size);
      size = other.size;
    }
  }

  Draft(Draft&& other) noexcept
      : data(std::exchange(other.data, nullptr)),
        size(std::exchange(other.size, 0)),
        capacity(std::exchange(other.capacity, 0)) {}

  ~Draft() { delete[] data; }

  friend void swap(Draft& a, Draft& b) noexcept {
    using std::swap;
    swap(a.data, b.data);
    swap(a.size, b.size);
    swap(a.capacity, b.capacity);
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(*this, copy);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this == &other) {
      Draft dropped(std::move(other));  // self-move: просто опустошаем
      return *this;
    }
    Draft tmp(std::move(other));
    swap(*this, tmp);
    return *this;
  }

  void append(const char* s) {
    size_t n = std::strlen(s);
    Reserve(size + n);
    std::memcpy(data + size, s, n);
    size += n;
  }

  void append(const std::string& s) { append(s.c_str()); }

  void clear() { size = 0; }

  size_t length() const { return size; }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size == 0) return os << "(empty)";
    for (size_t i = 0; i < d.size; ++i) os << d.data[i];
    return os;
  }

 private:
  static const size_t kStep = 16;

  void Reserve(size_t need) {
    if (need <= capacity) return;
    size_t cap = capacity;
    while (cap < need) cap += kStep;
    char* fresh = new char[cap];
    if (size) std::memcpy(fresh, data, size);
    delete[] data;
    data = fresh;
    capacity = cap;
  }

  char* data = nullptr;
  size_t size = 0;
  size_t capacity = 0;
};

std::map<std::string, Draft> drafts;

Draft* Get(const std::string& name) {
  auto it = drafts.find(name);
  return it == drafts.end() ? nullptr : &it->second;
}

int main() {
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string cmd, x, y;
    in >> cmd >> x >> y;
    if (cmd == "quit") break;

    Draft* dx = Get(x);
    Draft* dy = Get(y);
    bool bad = false;

    if (cmd == "new") {
      if (x.empty())
        bad = true;
      else
        drafts[x] = Draft();
    } else if (cmd == "append") {
      if (!dx || y.empty())
        bad = true;
      else
        dx->append(y);
    } else if (cmd == "copy") {
      if (!dx || !dy)
        bad = true;
      else
        *dx = *dy;
    } else if (cmd == "move") {
      if (!dx || !dy)
        bad = true;
      else
        *dx = std::move(*dy);
    } else if (cmd == "show") {
      if (!dx)
        bad = true;
      else
        std::cout << *dx << '\n';
    } else if (cmd == "clear") {
      if (!dx)
        bad = true;
      else
        dx->clear();
    } else if (cmd == "len") {
      if (!dx)
        bad = true;
      else
        std::cout << dx->length() << '\n';
    } else {
      bad = true;
    }

    if (bad) std::cout << "error\n";
  }
  return 0;
}
