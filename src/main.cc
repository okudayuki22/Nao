#include <iostream>
#include <string>

int main(int argc, char *argv[]){
    char ki = '"';

    if(argc < 2){
        std::cerr << "Not enough Arguments was turned." << std::endl;
        std::cerr << "Usage: taka <input.nao>" << std::endl;
        std::cerr << "Type " << ki << "taka --help" << ki << " to find more out" << std::endl;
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

    return 0;
}