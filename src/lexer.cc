#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <ios>
#include <iostream>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

#include "../include/nao/keywords_list.hh"

enum class TokenType {
    EXIT,
    INT_LIT,
    SEMI
};

struct Token{
    TokenType type;
    std::optional<std::string> value {};
};

void lexer(std::string filename){
    
    std::vector<Token> tokens {};
    
    unsigned int idx{};
    char buffer[256] {};
    auto add = [&]( char it ) -> void {
        if ( idx == std::size( buffer ) - 1 ) {
            return;  // cant add
        }
        buffer[ idx ] = it;
        idx += 1;
    };
    
    char current;
    std::fstream input(filename, std::ios::in);

    if(input.fail()){
        std::cerr << "Taka: Couldn't open File." << std::endl;
        exit(1);
    }

    if(input.is_open()){
        while(input.get(current)){
            if(std::isalpha(current)){
                add(current);
                std::cout << buffer << std::endl;
            }
            if(std::isdigit(current)){
                add(current);
                std::cout << buffer << std::endl;
                tokens.push_back({.type = TokenType::INT_LIT, .value = buffer});
                std::fill(std::begin(buffer), std::end(buffer), '\0');
                idx = 0;
                std::cout << "INT LIT and Value to it has been added to the Token List" << std::endl;
            }
            if(buffer == exit_keyword){
                tokens.push_back({.type = TokenType::EXIT});
                std::fill(std::begin(buffer), std::end(buffer), '\0');
                idx = 0;
                std::cout << "Exit has been added to the Token List" << std::endl;
                continue;
            }
            if(std::isspace(current)){
                continue;
            }
        }
    }

    input.close();
}