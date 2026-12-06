#include <cstdlib>
#include <iostream>
#include <string>

#include "../include/nao/lexer.hh"

int main(int argc, char *argv[]){
    char chonchon = '"';

    if(argc < 2){
        std::cerr << "Not enough Arguments was turned." << std::endl;
        std::cerr << "Usage: taka <input.nao>" << std::endl;
        std::cerr << "Type " << chonchon << "taka --help" << chonchon << " to find more out" << std::endl;
        return 1;
    }

    std::string help_arg = "--help";
    std::string version_arg = "--version";

    if(argv[1] == help_arg){
        std::cout << "Write this Text Later" << std::endl;
        return 0;
    }
    if(argv[1] == version_arg){
        std::cout << "Taka Version: 1.0" << std::endl;
        std::cout << "Taka target Platform: x86_64-pc-linux-gnu" << std::endl;
        return 0;
    }

    lexer(argv[1]);

    std::system("nasm -f elf64 out.s");
    std::system("ld -o out out.o");

    return 0;
}