#include<iostream>
#include "lexer.h"
#include "common.h"
#include<vector>
#include<fstream>
int main(int argc, char* argv[]){
    std::fstream file(argv[1],std::ios::ate | std::ios::in);
    std::cout<<"Reading source file: "<<argv[1]<<std::endl;


    const char* filePath = argv[1];
    int size = file.tellg();
    if(!file.is_open()){
        throw std::runtime_error("failed to open source file: " + std::string(filePath));
        return 0;
    }
    file.seekg(0,std::ios::beg);
    char* buffer = new char[size + 1];
    file.read(buffer,size);
    std::vector<Token> tokenStream = parse(buffer,size);

    for(Token token : tokenStream){
        std::visit([](auto& val){
            std::cout<<val;
        },token.value);
    }
    return 0;
}