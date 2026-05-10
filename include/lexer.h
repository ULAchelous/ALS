#pragma once
#include<iostream>
#include<variant>
#include "common.h"
#include<vector>

using TokenValueType = std::variant<std::string,int,float>;

enum class PARSER_STATE{
    SYMBOL,
    STRING,
    INTEGER,
    EXPRESSION,
    FLOAT,
    ERROR
};

struct Token{
    TOKEN_TYPE type;
    TokenValueType value;
};

std::vector<Token> parse(char* buffer,int size);

