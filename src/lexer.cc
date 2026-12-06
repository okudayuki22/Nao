#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <ios>
#include <iostream>
#include <iterator>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#include "../include/nao/keyword_list.hh"

enum class TokenType { EXIT, INT_LIT, SEMI };

struct Token {
  TokenType type;
  std::optional<std::string> value{};
};

std::string tokens_to_asm(const std::vector<Token> &tokens) {
  std::stringstream output;
  output << "global _start\n_start:\n";
  for (int i = 0; i < tokens.size(); i++) {
    const Token &token = tokens.at(i);
    if (token.type == TokenType::EXIT) {
      if (i + 1 < tokens.size() &&
          tokens.at(i + 1).type == TokenType::INT_LIT) {
        if (i + 2 < tokens.size() && tokens.at(i + 2).type == TokenType::SEMI) {
          output << "    mov rax, 60\n";
          output << "    mov rdi, " << tokens.at(i + 1).value.value() << "\n";
          output << "    syscall";
        }
      }
    }
  }
  return output.str();
}

void lexer(std::string filename) {

  std::vector<Token> tokens{};
  std::string number_literal;

  unsigned int idx{};
  char buffer[256]{};

  auto add = [&](char it) -> void {
    if (idx == std::size(buffer) - 1) {
      return; // cant add
    }
    buffer[idx] = it;
    idx += 1;
  };

  char current;
  std::fstream input(filename, std::ios::in);

  if (input.fail()) {
    std::cerr << "Taka: Couldn't open File." << std::endl;
    exit(1);
  }

  if (input.is_open()) {
    while (input.get(current)) {
      if (std::isdigit(current)) {
        number_literal += current;
        continue;
      }
      if (!number_literal.empty()) {
        tokens.push_back({.type = TokenType::INT_LIT, .value = number_literal});
        number_literal.clear();
      }

      if (std::isalpha(current)) {
        add(current);
        std::cout << buffer << std::endl;
      }
      if (buffer == exit_keyword) {
        tokens.push_back({.type = TokenType::EXIT});
        std::fill(std::begin(buffer), std::end(buffer), '\0');
        idx = 0;
        std::cout << "EXIT has been added to the Token List" << std::endl;
        continue;
      } else if (std::isdigit(current)) {
        add(current);
        tokens.push_back({.type = TokenType::INT_LIT, .value = buffer});
      } else if (current == ';') {
        tokens.push_back({.type = TokenType::SEMI});
        std::fill(std::begin(buffer), std::end(buffer), '\0');
        idx = 0;
        std::cout << "SEMI and Value to it has been added to the Token List"
                  << std::endl;
      }
      if (std::isspace(current)) {
        continue;
      }
    }
  }

  if (!number_literal.empty()) {
    tokens.push_back({.type = TokenType::INT_LIT, .value = number_literal});
  }

  input.close();

  std::cout << tokens_to_asm(tokens) << std::endl;

  {
    std::fstream file("out.s", std::ios::out);
    file << tokens_to_asm(tokens);
  }
}