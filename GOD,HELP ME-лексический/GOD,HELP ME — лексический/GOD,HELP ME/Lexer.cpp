#include "Lexer.h"

char Lexer::peek() const {
    return (pos < source.size()) ? source[pos] : '\0';
}

char Lexer::peekAt(size_t offset) const {
    return (pos + offset < source.size()) ? source[pos + offset] : '\0';
}

char Lexer::get() {
    char c = source[pos++];
    if (c == '\n')
    { 
        ++line;
        column = 1;
    }
    else 
    { 
        ++column;
    }
    return c;
}

void Lexer::skipWhitespace() {
    while (pos < source.size()) {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') 
        {
            get();
        }
        else
        {
            break;
        }
    }
}

bool Lexer::isLetter(char c) const {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
bool Lexer::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool Lexer::isKeyword(const string& s) const {
    return s == "PROGRAM" || s == "BEGIN" || s == "END" ||
        s == "INTEGER" || s == "IF" || s == "THEN" ||
        s == "ELSE";
}

bool Lexer::tryReadRelOp(string& outOp) {
    if (!isLetter(peekAt(0)) || !isLetter(peekAt(1)) || peekAt(2) != '.')
    {
        return false;
    }

    string cand = ".";
    cand += peekAt(0);
    cand += peekAt(1);
    cand += '.';

    if (cand != ".EQ." && cand != ".NE." && cand != ".GE." &&
        cand != ".GT." && cand != ".LE." && cand != ".LT.")
    {
        return false;
    }

    get(); get(); get();
    outOp = cand;
    return true;
}

Token Lexer::makeToken(const string& lexeme, const string& type,
    int ln, int col) {
    int idx = hashTable->insert(lexeme, type);
    return Token(lexeme, type, ln, col, idx);
}

Lexer::Lexer(const string& src, HashTable* ht)
    : source(src), pos(0), line(1), column(1), hashTable(ht) {}

Token Lexer::getNextToken() {
    skipWhitespace();

    if (pos >= source.size())
    {
        return Token("", "EOF", line, column, -1);
    }

    int  startLine = line;
    int  startCol = column;
    char c = peek();

    if (c == '=') { get(); return makeToken("=", "ASSIGN", startLine, startCol); }
    if (c == '(') { get(); return makeToken("(", "LPAREN", startLine, startCol); }
    if (c == ')') { get(); return makeToken(")", "RPAREN", startLine, startCol); }
    if (c == ',') { get(); return makeToken(",", "COMMA", startLine, startCol); }
    if (c == '+') { get(); return makeToken("+", "PLUS", startLine, startCol); }
    if (c == '-') { get(); return makeToken("-", "MINUS", startLine, startCol); }

    if (c == '.') {
        get();
        string op;
        if (tryReadRelOp(op))
        {
            return makeToken(op, "REL_OP", startLine, startCol);
        }

        errors.push_back(Token("Недопустимая лексема: '.'", "ERROR",
            startLine, startCol, -1));
        return Token(".", "ERROR", startLine, startCol, -1);
    }

    if (isLetter(c)) {
        string buf;
        while (isLetter(peek())) 
        {
            buf += get();
        }
        string type = isKeyword(buf) ? "KEYWORD" : "ID";
        return makeToken(buf, type, startLine, startCol);
    }

    if (isDigit(c)) {
        string buf;
        while (isDigit(peek())) buf += get();

        if (isLetter(peek())) { 
            while (isLetter(peek()) || isDigit(peek()))
            {
                get();
            }
            errors.push_back(Token("Некорректная лексема: цифры и буквы слитно",
                "ERROR", startLine, startCol, -1));
            return Token(buf, "ERROR", startLine, startCol, -1);
        }
        return makeToken(buf, "CONST", startLine, startCol);
    }

    get();
    errors.push_back(Token(string("Недопустимый символ: '") + c + "'",
        "ERROR", startLine, startCol, -1));
    return Token(string(1, c), "ERROR", startLine, startCol, -1);
}