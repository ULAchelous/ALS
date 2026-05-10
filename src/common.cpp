#include "common.h"
#include<iostream>

bool isLetter(char c){
    if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        return true;
    return false;
}
bool isNumber(char c){
    if(c >= '0' && c <= '9')
        return true;
    return false;
    
}
bool isOperator(char c){
    if(c == '+' || c == '-' || c == '|' || c == '&' || c == '*' || c == '/' || c == '=' || c == '>' || c == '<')
        return true;
    return false;
}
bool isStartOfField(char c){
    if(c == '(' || c == '{')
        return true;
    return false;
}
bool isEndOfField(char c){
    if(c == ')' || c == '}')
        return true;
    return false;
}
bool isEndOfToken(char c){
    if(c == ' ' || c == ';' || c == ',')
        return true;
    return false;
}

int parseInt(std::string buffer){
    int result = 0;
    for(long i =buffer.size()-1;i>=0;i--){
        int digit = buffer[i] - '0';
        for(int j=0;j<i;j++)
            digit *= 10;
        result += digit;
    }
    return result;
}

float parseFloat(std::string buffer){
    int pointIdx = buffer.find('.');
    int intger = parseInt(buffer.substr(0,pointIdx));
    float fraction = 0;
    for(long i = pointIdx + 1;i<buffer.size();i++){
        float digit = buffer[i] = '0';
        for(int j=pointIdx + 1;j<i;j++)
            digit *= 0.1;
        fraction += digit;
    }
    return intger + fraction;
}

void error(std::string reason,ERROR_TYPE type){
    switch(type){
        case ERROR_TYPE::UNKNOWN_SYMBOL:{
            std::cout<<"Unknown symbol :"<<reason;
            break;
        }
        case ERROR_TYPE::NOT_A_NUMBER:{
            std::cout<<"Not A Number :"<<reason;
            break;
        }
        case ERROR_TYPE::INCORECT_EXPRESSION:{
            std::cout<<"Incorect expression :"<<reason;
            break;
        }
    }
}