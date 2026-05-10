#include<iostream>
#include<vector>
#include "common.h"
#include "lexer.h"
std::vector<Token> parse(char* buffer,int size){
    std::vector<Token> tokenStream;
    PARSER_STATE state = PARSER_STATE::SYMBOL;
    char* textBuffer = new char[256];
    char* bufPtr = &textBuffer[0];
    for(int idx =0;idx <= size;idx++){
        char byte = buffer[idx];
        switch(state){
            case PARSER_STATE::SYMBOL:{
                if(byte == '\"'){
                    if(bufPtr != textBuffer)//指针是否在缓冲区开头
                        tokenStream.push_back({TOKEN_TYPE::SYMBOL,std::string(textBuffer,bufPtr - textBuffer)});//存储当前字符之前缓冲区中的Token
                    bufPtr = textBuffer;
                    state = PARSER_STATE::STRING;
                }else if(isNumber(byte)){
                    if(bufPtr != textBuffer)//指针是否在缓冲区开头
                        tokenStream.push_back({TOKEN_TYPE::SYMBOL,std::string(textBuffer,bufPtr - textBuffer)});//存储当前字符之前缓冲区中的Token
                    bufPtr = textBuffer;
                    *bufPtr = byte;
                    bufPtr++;//指针自增，方便存入后续字符（数字中）
                    state = PARSER_STATE::INTEGER;
                }else if(isStartOfField(byte) || isEndOfField(byte) || isOperator(byte) || isEndOfToken(byte)){
                    if(bufPtr != textBuffer)
                        tokenStream.push_back({TOKEN_TYPE::SYMBOL,std::string(textBuffer,bufPtr - textBuffer)});
                    if(isStartOfField(byte) || isEndOfField(byte))
                        tokenStream.push_back({TOKEN_TYPE::MARKER,std::string(1,byte)});
                    if(isOperator(byte))
                        tokenStream.push_back({TOKEN_TYPE::OPERATOR,std::string(1,byte)});
                    bufPtr = textBuffer;
                }else{
                    *bufPtr = byte;
                    bufPtr++;
                }
                break;
            }
            case PARSER_STATE::STRING:{
                if(byte == '\"'){
                    if(bufPtr != textBuffer)
                        tokenStream.push_back({TOKEN_TYPE::STRING,std::string(textBuffer,bufPtr - textBuffer)});
                    bufPtr = textBuffer;
                    state = PARSER_STATE::SYMBOL;
                } else if(byte == '\0'){
                    error("Unexcepted EndOfFile",ERROR_TYPE::UNKNOWN_SYMBOL);
                    bufPtr = textBuffer;
                    state = PARSER_STATE::ERROR;
                }else {
                    *bufPtr = byte;
                    bufPtr++;
                }
                break;
            }
            case PARSER_STATE::ERROR:{
                if(isEndOfToken(byte) || isEndOfField(byte)){
                    bufPtr++;
                    state = PARSER_STATE::SYMBOL;
                }
                break;
            }
            case PARSER_STATE::INTEGER:{
                if(byte == '.'){
                    *bufPtr = byte;
                    bufPtr++; //存储当前字符
                    state = PARSER_STATE::FLOAT;
                }else if(isEndOfToken(byte) || isOperator(byte) || isEndOfField(byte)){
                    if(bufPtr != textBuffer)
                        tokenStream.push_back({TOKEN_TYPE::INT,parseInt(std::string(textBuffer,bufPtr - textBuffer))});
                    if(byte != ' ') tokenStream.push_back({TOKEN_TYPE::MARKER,std::string(1,byte)});
                    bufPtr = textBuffer;
                    state = PARSER_STATE::SYMBOL;
                }else if(isStartOfField(byte)){//数字后跟标记符、不符合语法故报错
                    error("???",ERROR_TYPE::UNKNOWN_SYMBOL);
                    bufPtr = textBuffer;
                    state = PARSER_STATE::ERROR;
                }else if(byte == '\0'){
                    error("Unexcepted EndOfFile",ERROR_TYPE::UNKNOWN_SYMBOL);
                    bufPtr = textBuffer;
                    state = PARSER_STATE::ERROR;
                }else{
                    *bufPtr = byte;
                    bufPtr++;                   
                }
                break;
            }
            case PARSER_STATE::FLOAT:{
                if(byte == '.'){
                    error("Unexcepted Charactor \'"+std::string(1,byte)+"\'",ERROR_TYPE::UNKNOWN_SYMBOL);
                    bufPtr = textBuffer;
                    state = PARSER_STATE::ERROR;
                }else if(isStartOfField(byte)){//数字后跟标记符、不符合语法故报错
                    error("???",ERROR_TYPE::UNKNOWN_SYMBOL);
                    bufPtr = textBuffer;
                    state = PARSER_STATE::ERROR;
                }else if(isEndOfToken(byte) || isOperator(byte) || isEndOfField(byte)){
                    if(bufPtr != textBuffer)
                        tokenStream.push_back({TOKEN_TYPE::FLOAT,parseFloat(std::string(textBuffer,bufPtr - textBuffer))});
                    if(byte != ' ') tokenStream.push_back({TOKEN_TYPE::MARKER,std::string(1,byte)});
                    bufPtr = textBuffer;
                    state = PARSER_STATE::SYMBOL;
                }else if(byte == '\0'){
                    error("Unexcepted EndOfFile",ERROR_TYPE::UNKNOWN_SYMBOL);
                    bufPtr = textBuffer;
                    state = PARSER_STATE::ERROR;
                }else{
                    *bufPtr = byte;
                    bufPtr++;                   
                }
                break;
            }
        }
    }
    delete[] textBuffer;
    return tokenStream;
}