#pragma once
#include<variant>
#include<iostream>
#include<memory>
#include<vector>
#include "common.h"

class LiterialNode;
class BinExpressNode;
class VarDeclNode;
class FuncDeclNode;
class IfStateNode;
class CallExpressNode;

using LiterialValue = std::variant<int,float,std::string>;
using ExpressionValue = std::variant<LiterialValue,std::shared_ptr<BinExpressNode>>;
class ASTNode : public std::enable_shared_from_this<ASTNode>{
    public:
        std::weak_ptr<ASTNode> parent;
        std::vector<std::shared_ptr<ASTNode>> children;
        long long content;
        ASTNode(long long content):content(content){};
        void addChild(std::shared_ptr<ASTNode> child){
            (*child).parent = shared_from_this();
            children.push_back(child);
        }
};

class LiterialNode:public ASTNode{
    public:
        LiterialValue content;
        LiterialNode(LiterialValue content):ASTNode(0){
            this->content = content;
        };
};

class VarDeclNode:public ASTNode{
    public:
        std::string variable;
        LiterialValue content;
        VarDeclNode(std::string var,LiterialValue content):ASTNode(0){
            variable = var;
            this->content = content;
        }
};
class FuncDeclNode:public ASTNode{
    public:
        std::string name;
        std::vector<std::string> content;
        FuncDeclNode(std::string name,std::vector<std::string> args):ASTNode(0){
            this->name = name;
            this->content = args;
        }
};
class IfStateNode:public ASTNode{
    public:
        ExpressionValue content;
        IfStateNode(ExpressionValue expression):ASTNode(0){
            this->content = expression;
        }
};
class CallExpressNode:public ASTNode{
    public:
        std::string function;
        std::vector<ExpressionValue> content;
        CallExpressNode(std::string func,std::vector<ExpressionValue> args):ASTNode(0){
            function = func;
            this->content = args;
        }
};
class BinExpressNode:public ASTNode{
    public:
        std::shared_ptr<ExpressionValue> left;
        std::shared_ptr<ExpressionValue> right;
        BinExpressNode(std::shared_ptr<ExpressionValue> l,std::shared_ptr<ExpressionValue> r,BINARY_OPERATOR_TYPE content):ASTNode(0){
            left = l;
            right = r;
        }

};