#pragma once
#include <string>
#include "Token.h"
#include "HashTable.h"
#include "MyVector.h"
#include "Error.h"
using namespace std;

class Lexer {
private:
    string source;
    size_t pos;
    int    line;
    int    column;

    HashTable* hashTable;
    MyVector<CompilerError> errors;

    char peek() const;
    char peekAt(size_t offset) const;
    char get();
    void skipWhitespace();

    bool isLetter(char c) const;
    bool isDigit(char c)  const;
    bool isKeyword(const string& s) const;
    bool tryReadRelOp(string& outOp);

    Token makeToken(const string& lexeme, const string& type,
        int ln, int col);

public:
    Lexer(const string& src, HashTable* ht);

    Token getNextToken();
    const MyVector<CompilerError>& getErrors() const { return errors; }
};