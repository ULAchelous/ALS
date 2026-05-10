#pragma once
#include<iostream>
#include<unordered_map>

enum class BINARY_OPERATOR_TYPE{
    PLUS,
    EQUALS,
    MINUS,
    OR,
    AND,
    MULTIPLY,
    DIVIDE,
    MODULO
};
enum class VM_COMMANDS{
    SAVE,
    LOAD,
    INVOKE,
};
enum class TOKEN_TYPE{
    INT,
    FLOAT,
    STRING,
    SYMBOL,
    OPERATOR,
    MARKER
};
enum class ERROR_TYPE{
    UNKNOWN_SYMBOL,
    INCORECT_EXPRESSION,
    NOT_A_NUMBER
};

std::unordered_map<std::string,int> keywordSet = {
    {"if",1},
    {"else-if",2},
    {"else",3},
    {"for",4},
    {"while",5},
    {"var",6},
    {"func",7}
};

bool isLetter(char c);
bool isNumber(char c);
bool isOperator(char c);
bool isStartOfField(char c);
bool isEndOfField(char c);
bool isEndOfToken(char c);
int parseInt(std::string buffer);
float parseFloat(std::string buffer);
void error(std::string reason,ERROR_TYPE type);