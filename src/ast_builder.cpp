#include "ast.h"
#include "common.h"
#include "lexer.h"
#include<iostream>
#include<memory>
#include<vector>

ASTNode parseASTNode(std::vector<Token> tokenStream){
    for(Token token : tokenStream){
        switch(token.type){
            case TOKEN_TYPE::SYMBOL:{
                std::string value = std::get<std::string>(token.value);
                keywordSet.find(value);
            }
        }
    }
}