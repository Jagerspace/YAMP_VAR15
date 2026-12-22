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
    if (peekAt(0) != '.' || !isLetter(peekAt(1)) ||
        !isLetter(peekAt(2)) || peekAt(3) != '.') {
        return false;
    }

    string cand = ".";
    cand += peekAt(1);
    cand += peekAt(2);
    cand += '.';

    if (cand != ".EQ." && cand != ".NE." && cand != ".GE." &&
        cand != ".GT." && cand != ".LE." && cand != ".LT.") {
        return false;
    }

    get(); get(); get(); get();
    outOp = cand;
    return true;
}

Token Lexer::makeToken(const string& lexeme, const string& type,
    int ln, int col) {
    int idx = hashTable->insert(lexeme, type);
    if (idx == -1) {
        errors.push_back(CompilerError(ln, col, "Лексическая", "Хеш-таблица переполнена"));
    }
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
        string op;
        if (tryReadRelOp(op)) return makeToken(op, "REL_OP", startLine, startCol);
        string bad = get() ? "." : "";
        while (isLetter(peek())) bad += get();
        if (peek() == '.') bad += get();
        errors.push_back(CompilerError(startLine, startCol, "Лексическая", "Недопустимая лексема: '" + bad + "'"));
        return Token(bad, "ERROR", startLine, startCol, -1);
    }
    if (isLetter(c)) {
        string buf;
        while (isLetter(peek())) {
            buf += get();
        }
        if (isDigit(peek())) {
            while (isLetter(peek()) || isDigit(peek())) {
                buf += get();
            }
            errors.push_back(CompilerError(startLine, startCol, "Лексическая",
                "Некорректная лексема: идентификатор не может содержать цифры"));
            return Token(buf, "ERROR", startLine, startCol, -1);
        }
        string type = isKeyword(buf) ? "KEYWORD" : "ID";
        return makeToken(buf, type, startLine, startCol);
    }

    if (isDigit(c)) {
        string buf;
        buf += get();
        if (buf[0] == '0' && isDigit(peek())) {
            while (isDigit(peek()) || isLetter(peek())) {
                buf += get();
            }
            errors.push_back(CompilerError(startLine, startCol, "Лексическая",
                "Некорректная лексема: число с ведущим нулём"));
            return Token(buf, "ERROR", startLine, startCol, -1);
        }
        if (isLetter(peek())) {
            while (isLetter(peek()) || isDigit(peek())) {
                buf += get();
            }
            errors.push_back(CompilerError(startLine, startCol, "Лексическая",
                "Некорректная лексема: идентификатор не может начинаться с цифры"));
            return Token(buf, "ERROR", startLine, startCol, -1);
        }
        while (isDigit(peek())) buf += get();
        if (isLetter(peek())) {
            while (isLetter(peek()) || isDigit(peek())) {
                buf += get();
            }
            errors.push_back(CompilerError(startLine, startCol, "Лексическая",
                "Некорректная лексема: цифры и буквы слитно"));
            return Token(buf, "ERROR", startLine, startCol, -1);
        }
        return makeToken(buf, "CONST", startLine, startCol);
    }

    get();
    errors.push_back(CompilerError(startLine, startCol, "Лексическая",
        string("Недопустимый символ: '") + c + "'"));
    return Token(string(1, c), "ERROR", startLine, startCol, -1);
}