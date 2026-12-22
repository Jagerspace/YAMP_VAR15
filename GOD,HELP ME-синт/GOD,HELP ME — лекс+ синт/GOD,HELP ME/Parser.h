#pragma once
#include <fstream>
#include "Token.h"
#include "MyVector.h"
#include "Drevo.h"
#include "Error.h"
#include "Lexer.h"
using namespace std;

class Parser {
private:
    Lexer* lexer;
    Token current;
    Token next;
    bool hasNext;
    MyVector<CompilerError> errors;
    bool panicMode;

    Token currentToken() const { return current; }
    Token peekToken();
    void  advance();
    bool  match(const string& type);
    bool  expect(const string& type, const string& errorMsg);
    void  synchronize();

    Drevo* parseProgram();
    Drevo* parseBegin();
    Drevo* parseEnd();
    Drevo* parseDescriptions();
    Drevo* parseOperators();
    Drevo* parseDescr();
    Drevo* parseType();
    Drevo* parseVarList();
    Drevo* parseOp();
    Drevo* parseSimpleExpr();
    Drevo* parseExpr();
    Drevo* parseCondition();
    Drevo* parseRelationOperators();
    Drevo* parseId();
    Drevo* parseConst();

public:
    Parser(Lexer* l);
    Drevo* parse();
    const MyVector<CompilerError>& getErrors() const { return errors; }
    void printTree(Drevo* node, ofstream& out, int depth = 0);
};