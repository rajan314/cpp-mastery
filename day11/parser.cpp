#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

struct Command {
    std::string action;                       // "BUY", "PRICE", "NOTE"
    std::string symbol;                       // "INFY" (may be empty)
    std::variant<int, std::string> arg;       // 100, or "hello"
};

// Split "BUY INFY 100" into {"BUY", "INFY", "100"}
std::vector<std::string_view> split(std::string_view text) {
    std::vector<std::string_view> words;
    // TODO 1: use find(' ') and substr in a loop, like view.cpp
    std::size_t start = 0;
    while(start< text.size()){
      auto space  = text.find(' ',start);
      if(space == std::string_view::npos){
        words.push_back(text.substr(start , space -start));
        break;
      }
      words.push_back(text.substr(start , space - start));

      start = space +1;
    }
    return words;
}

std::optional<Command> parse(std::string_view line) {
    auto words = split(line);
    if (words.empty()) {
        return std::nullopt;
    }
    if(words[0] == "BUY" && words.size() ==3){
      return Command{
        "BUY",
        std::string(words[1]),
        std::stoi(std::string(words[2]))
      };
    }
    if(words[0] == "PRICE" && words.size() == 2){
      return Command{
        "PRICE",
        std::string(words[1]),
        0
      };
    }
    if(words[0] == "NOTE" && words.size()==2){
      return Command{
        "NOTE",
        "",
        std::string(words[1])
      };
    }

    return std::nullopt;
}

int main() {
    std::vector<std::string> inputs = {
        "BUY INFY 100", "PRICE TCS", "NOTE hello", "SELL", ""
    };
    for (const auto& line : inputs) {
        auto cmd = parse(line);
        if (!cmd) {
            std::cout << "Invalid: '" << line << "'\n";
            continue;
        }
        std::cout << cmd->action << " " << cmd->symbol << " ";
        std::visit([](const auto& a) { std::cout << a; }, cmd->arg);
        std::cout << '\n';
    }
}