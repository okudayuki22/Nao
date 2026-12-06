#include <cctype>
#include <cstdlib>
#include <fstream>
#include <ios>
#include <iostream>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

enum class TokenType {
    EXIT,
    INT_LIT,
    SEMI
};

struct Token{
    TokenType type;
    std::optional<std::string> value {};
};

std::string tokens_to_asm(const std::vector<Token>& tokens){
    std::stringstream output;
    output << "global _start\n_start:\n";
    for(int i = 0; i < tokens.size(); i++){
        const Token& token = tokens.at(i);
        if(token.type == TokenType::EXIT){
            if(i + 1 < tokens.size() && tokens.at(i + 1).type == TokenType::INT_LIT){
                if(i + 2 < tokens.size() && tokens.at(i + 2).type == TokenType::SEMI){
                    output << "    mov rax, 60\n";
                    output << "    mov rdi, " << tokens.at(i +1).value.value() << "\n";
                    output << "    syscall";
                }
            }
        }
    }
    return output.str();
}

void lexer(std::string filename){
    
    std::vector<Token> tokens {};
    std::string buffer;
    
    
    char current;
    std::fstream input(filename, std::ios::in);

    if(input.fail()){
        std::cerr << "Taka: Couldn't open File." << std::endl;
        exit(1);
    }

    if(input.is_open()){
        while(input.get(current)){
            if(std::isalpha(current)){
                buffer.push_back(current);
                std::cout << buffer << std::endl;
            }
            if(current == ';'){
                buffer.push_back(current);
                std::cout << buffer << std::endl;
                tokens.push_back({.type = TokenType::SEMI});
                buffer.clear();
                std::cout << "SEMI and Value to it has been added to the Token List" << std::endl;
            }
           if(std::isdigit(current)){
                buffer.push_back(current);
                std::cout << buffer << std::endl;
                tokens.push_back({.type = TokenType::INT_LIT, .value = buffer});
                buffer.clear();
                std::cout << "INT LIT and Value to it has been added to the Token List" << std::endl;
            }
            if(buffer == "exit"){
                tokens.push_back({.type = TokenType::EXIT});
                buffer.clear();
                std::cout << "EXIT has been added to the Token List" << std::endl;
                continue;
            }
            if(std::isspace(current)){
                continue;
            }
        }
    }

    input.close();

    std::cout << tokens_to_asm(tokens) << std::endl;

    {
        std::fstream file("out.s", std::ios::out);
        file << tokens_to_asm(tokens);
    }

}