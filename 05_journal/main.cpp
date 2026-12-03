// Своя команда: debts
// Печатает номера работ, за которые стоит балл ниже 4 (такие считаем долгами),
// через пробел в порядке сдачи. Если долгов нет, печатает (none).
// Если журнал вообще пустой, то это StateError "journal is empty".
//
//   add 1 3
//   add 2 9
//   add 5 0
//   debts   ->  1 5

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct JournalError : std::runtime_error {
  using std::runtime_error::runtime_error;
};

struct ParseError : JournalError {
  using JournalError::JournalError;
};

struct RangeError : JournalError {
  using JournalError::JournalError;
};

struct StateError : JournalError {
  using JournalError::JournalError;
};

const int kDebtBorder = 4;

class Journal {
 public:
  void Add(int lab, int score) {
    if (score < 0 || score > 10) {
      throw RangeError("score out of range");
    }
    entries_.push_back({lab, score});
  }

  void Undo() {
    if (entries_.empty()) {
      throw StateError("nothing to undo");
    }
    entries_.pop_back();
  }

  void List() const {
    if (entries_.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    std::string sep;
    for (const Entry& e : entries_) {
      std::cout << sep << e.lab << ':' << e.score;
      sep = " ";
    }
    std::cout << '\n';
  }

  void Debts() const {
    if (entries_.empty()) {
      throw StateError("journal is empty");
    }
    std::ostringstream out;
    for (const Entry& e : entries_) {
      if (e.score < kDebtBorder) {
        out << (out.tellp() > 0 ? " " : "") << e.lab;
      }
    }
    std::cout << (out.str().empty() ? "(none)" : out.str()) << '\n';
  }

 private:
  struct Entry {
    int lab;
    int score;
  };
  std::vector<Entry> entries_;
};

std::vector<std::string> Split(const std::string& line) {
  std::istringstream in(line);
  std::vector<std::string> words;
  std::string w;
  while (in >> w) {
    words.push_back(w);
  }
  return words;
}

int ToInt(const std::string& s) {
  std::istringstream in(s);
  int x = 0;
  char rest = 0;
  if (!(in >> x) || in >> rest) {
    throw ParseError("not a number: " + s);
  }
  return x;
}

void Execute(Journal& journal, const std::vector<std::string>& words) {
  const std::string& cmd = words[0];
  if (cmd == "add") {
    if (words.size() < 3) {
      throw ParseError("add needs id and score");
    }
    int lab = ToInt(words[1]);
    int score = ToInt(words[2]);
    journal.Add(lab, score);
  } else if (cmd == "undo") {
    journal.Undo();
  } else if (cmd == "list") {
    journal.List();
  } else if (cmd == "debts") {
    journal.Debts();
  } else {
    throw ParseError("unknown command");
  }
}

int main() {
  Journal journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::vector<std::string> words = Split(line);
    if (words.empty()) {
      continue;
    }
    if (words[0] == "stop") {
      break;
    }
    try {
      Execute(journal, words);
    } catch (const JournalError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}
