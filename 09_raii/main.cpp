// Ресурс: проектор в аудитории 412, его бронирует ProjectorLock.
// У каждого замка есть флаг held_, а общий статический счётчик taken_
// показывает, сколько проекторов сейчас занято. Отдаёт проектор только
// деструктор (внутри зовётся единственная функция Release).
// Копировать замок нельзя (= delete), перемещение тоже выключено,
// чтобы один и тот же проектор не освобождался дважды.
//
// Своё: метод Extend(minutes) продлевает бронь, пока проектор у нас.
// Захват и освобождение он не трогает, только копит время брони
// и печатает extended <name> to <всего минут>. Показан в сценарии 1.
//
// Как видно, что RAII сработал при исключении: в сценарии 2 throw летит
// из середины блока, никакого ручного освобождения нет, а строка
// released projector-412 всё равно стоит раньше error: simulated failure.
// После catch печатается состояние по счётчику taken_, и там free.

#include <iostream>
#include <stdexcept>
#include <string>

class ProjectorLock {
 public:
  explicit ProjectorLock(const std::string& name) : name_(name) {
    held_ = true;
    ++taken_;
    std::cout << "acquired " << name_ << '\n';
  }

  ~ProjectorLock() { Release(); }

  ProjectorLock(const ProjectorLock&) = delete;
  ProjectorLock& operator=(const ProjectorLock&) = delete;
  ProjectorLock(ProjectorLock&&) = delete;
  ProjectorLock& operator=(ProjectorLock&&) = delete;

  void use() const {
    if (held_) std::cout << "using " << name_ << '\n';
  }

  void Extend(int minutes) {
    if (!held_ || minutes <= 0) return;
    booked_ += minutes;
    std::cout << "extended " << name_ << " to " << booked_ << '\n';
  }

  static void Report() {
    if (taken_ == 0) {
      std::cout << "free\n";
    } else {
      std::cout << "busy:" << taken_ << '\n';
    }
  }

 private:
  void Release() {
    if (!held_) return;
    held_ = false;
    --taken_;
    std::cout << "released " << name_ << '\n';
  }

  std::string name_;
  bool held_ = false;
  int booked_ = 90;  // одна пара
  static int taken_;
};

int ProjectorLock::taken_ = 0;

void Lecture(bool breaks) {
  ProjectorLock lock("projector-412");
  if (breaks) {
    throw std::runtime_error("simulated failure");
  }
  lock.use();
  lock.Extend(15);
}

int main() {
  // сценарий 1, всё штатно
  Lecture(false);
  ProjectorLock::Report();

  // сценарий 2, посреди работы исключение
  try {
    Lecture(true);
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << '\n';
  }
  ProjectorLock::Report();
}
