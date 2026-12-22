#include "Parser.h"
#include <iostream>

using namespace std;

Parser::Parser(Lexer* l) : lexer(l), hasNext(false), panicMode(false) {
    current = lexer->getNextToken();
}

Token Parser::peekToken() {
    if (!hasNext) {
        next = lexer->getNextToken();
        hasNext = true;
    }
    return next;
}

void Parser::advance() {
    if (hasNext) {
        current = next;
        hasNext = false;
    }
    else {
        current = lexer->getNextToken();
    }
}

bool Parser::match(const string& type) {
    if (currentToken().getTokenType() == type) {
        advance();
        return true;
    }
    return false;
}

bool Parser::expect(const string& type, const string& errorMsg) {
    if (currentToken().getTokenType() == type) {
        advance();
        panicMode = false;
        return true;
    }
    Token t = currentToken();
    errors.push_back(CompilerError(t.getLine(), t.getColumn(), "Синтаксическая",
        "Ожидалось " + errorMsg + ", но найдено: '" + t.getTokenName() + "'"));
    panicMode = true;
    return false;
}

void Parser::synchronize() {
    panicMode = false;
    while (currentToken().getTokenType() != "EOF") {
        if (currentToken().getTokenType() == "IF" ||
            currentToken().getTokenType() == "INTEGER" ||
            currentToken().getTokenType() == "END") {
            return;
        }
        if (currentToken().getTokenType() == "ID") {
            Token nextTok = peekToken();
            if (nextTok.getTokenType() == "ASSIGN") {
                return;
            }
        }
        advance();
    }
}

Drevo* Parser::parse() {
    Drevo* root = parseProgram();
    if (currentToken().getTokenType() != "EOF") {
        errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
            "Синтаксическая", "Лишние символы после конца программы"));
    }
    return root;
}

Drevo* Parser::parseProgram() {
    Drevo* node = new Drevo("Program");
    node->addChild(parseBegin());
    node->addChild(parseDescriptions());
    node->addChild(parseOperators());
    node->addChild(parseEnd());
    return node;
}

Drevo* Parser::parseBegin() {
    Drevo* node = new Drevo("Begin");
    Token startTok = currentToken();
    if (expect("KEYWORD", "PROGRAM")) {
        if (startTok.getTokenName() != "PROGRAM" && startTok.getTokenName() != "BEGIN") {
            errors.push_back(CompilerError(startTok.getLine(), startTok.getColumn(),
                "Синтаксическая", "Ожидалось PROGRAM"));
        }
    }
    node->addChild(parseId());
    return node;
}

Drevo* Parser::parseEnd() {
    Drevo* node = new Drevo("End");

    if (currentToken().getTokenType() == "EOF") {
        return node;
    }

    Token startTok = currentToken();
    if (expect("KEYWORD", "END")) {
        if (startTok.getTokenName() != "END") {
            errors.push_back(CompilerError(startTok.getLine(), startTok.getColumn(),
                "Синтаксическая", "Ожидалось END"));
        }
        if (currentToken().getTokenType() == "ID") {
            node->addChild(parseId());
        }
    }
    return node;
}

Drevo* Parser::parseDescriptions() {
    Drevo* node = new Drevo("Descriptions");
    while (currentToken().getTokenType() == "KEYWORD" && currentToken().getTokenName() == "INTEGER") {
        node->addChild(parseDescr());
        if (panicMode) synchronize();
    }
    return node;
}

Drevo* Parser::parseOperators() {
    Drevo* node = new Drevo("Operators");
    while (currentToken().getTokenType() != "EOF" && currentToken().getTokenName() != "END") {

        if (currentToken().getTokenType() == "ID" ||
            (currentToken().getTokenType() == "KEYWORD" && currentToken().getTokenName() == "IF")) {

            if (currentToken().getTokenType() == "ID") {
                Token nextTok = peekToken();
                if (nextTok.getTokenType() != "ASSIGN") {
                    errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
                        "Синтаксическая", "Ожидалось '=' после идентификатора '" + currentToken().getTokenName() + "'"));
                    advance(); 
                    continue;
                }
            }
            node->addChild(parseOp());
            if (panicMode) synchronize();
        }
        else {
              advance();
        }
    }
    return node;
}

Drevo* Parser::parseDescr() {
    Drevo* node = new Drevo("Descr");
    node->addChild(parseType());
    node->addChild(parseVarList());
    return node;
}

Drevo* Parser::parseType() {
    Drevo* node = new Drevo("Type");
    Token startTok = currentToken();
    if (expect("KEYWORD", "INTEGER")) {
        if (startTok.getTokenName() != "INTEGER") {
            errors.push_back(CompilerError(startTok.getLine(), startTok.getColumn(),
                "Синтаксическая", "Ожидалось INTEGER"));
        }
        node->value = "INTEGER";
    }
    return node;
}

Drevo* Parser::parseVarList() {
    Drevo* node = new Drevo("VarList");
    node->addChild(parseId());
    while (match("COMMA")) {
        node->addChild(parseId());
    }
    return node;
}

Drevo* Parser::parseOp() {
    Drevo* node = new Drevo("Op");

    if (currentToken().getTokenType() == "ID") {
        node->addChild(parseId());
        if (!expect("ASSIGN", "'='")) {
            synchronize();
            return node;
        }
        node->addChild(parseExpr());
    }
    else if (currentToken().getTokenType() == "KEYWORD" && currentToken().getTokenName() == "IF") {
        advance();
        Drevo* ifNode = new Drevo("If");
        node->addChild(ifNode);

        ifNode->addChild(parseCondition());
        expect("KEYWORD", "THEN");

        Drevo* thenBlock = new Drevo("ThenBlock");
        while (currentToken().getTokenType() != "EOF" &&
            currentToken().getTokenName() != "ELSE" &&
            currentToken().getTokenName() != "END") {

            if (currentToken().getTokenType() == "ID") {
                Token nextTok = peekToken();
                if (nextTok.getTokenType() != "ASSIGN") {
                    errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
                        "Синтаксическая", "Ожидалось '=' после идентификатора '" + currentToken().getTokenName() + "'"));
                    advance();
                    continue;
                }
            }

            if (currentToken().getTokenType() == "ID" ||
                (currentToken().getTokenType() == "KEYWORD" && currentToken().getTokenName() == "IF")) {
                thenBlock->addChild(parseOp());
                if (panicMode) synchronize();
            }
            else {
                advance();
            }
        }
        ifNode->addChild(thenBlock);

        if (currentToken().getTokenType() == "KEYWORD" && currentToken().getTokenName() == "ELSE") {
            advance();
            Drevo* elseBlock = new Drevo("ElseBlock");
            while (currentToken().getTokenType() != "EOF" &&
                currentToken().getTokenName() != "END") {
                if (currentToken().getTokenType() == "ID") {
                    Token nextTok = peekToken();
                    if (nextTok.getTokenType() != "ASSIGN") {
                        errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
                            "Синтаксическая", "Ожидалось '=' после идентификатора '" + currentToken().getTokenName() + "'"));
                        advance();
                        continue;
                    }
                }

                if (currentToken().getTokenType() == "ID" ||
                    (currentToken().getTokenType() == "KEYWORD" && currentToken().getTokenName() == "IF")) {
                    elseBlock->addChild(parseOp());
                    if (panicMode) synchronize();
                }
                else {
                    advance();
                }
            }
            ifNode->addChild(elseBlock);
        }
    }
    else {
        errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
            "Синтаксическая", "Ожидался идентификатор или IF"));
        panicMode = true;
    }
    return node;
}

Drevo* Parser::parseSimpleExpr() {
    Drevo* node = new Drevo("SimpleExpr");
    if (currentToken().getTokenType() == "ID") {
        node->addChild(parseId());
    }
    else if (currentToken().getTokenType() == "CONST") {
        node->addChild(parseConst());
    }
    else if (match("LPAREN")) {
        node->addChild(parseExpr());
        expect("RPAREN", "')'");
    }
    else {
        errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
            "Синтаксическая", "Ожидалось выражение"));
        panicMode = true;
        if (currentToken().getTokenType() == "ERROR") {
            advance();
        }
    }
    return node;
}

Drevo* Parser::parseExpr() {
    Drevo* node = new Drevo("Expr");
    node->addChild(parseSimpleExpr());
    if (panicMode) {
        return node;
    }
    while (currentToken().getTokenType() == "PLUS" || currentToken().getTokenType() == "MINUS") {
        Drevo* opNode = new Drevo("ExprOp", currentToken().getTokenName());
        advance();
        opNode->addChild(parseSimpleExpr());
        node->addChild(opNode);
    }
    return node;
}

Drevo* Parser::parseCondition() {
    Drevo* node = new Drevo("Condition");
    node->addChild(parseExpr());
    node->addChild(parseRelationOperators());
    node->addChild(parseExpr());
    return node;
}

Drevo* Parser::parseRelationOperators() {
    Drevo* node = new Drevo("RelationOperators");
    if (currentToken().getTokenType() == "REL_OP") {
        node->value = currentToken().getTokenName();
        advance();
        panicMode = false;
    }
    else {
        errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
            "Синтаксическая", "Ожидался оператор сравнения (.EQ., .GT. и т.д.)"));
        panicMode = true;
        if (currentToken().getTokenType() == "ERROR") {
            advance();
        }
    }
    return node;
}

Drevo* Parser::parseId() {
    Token t = currentToken();
    Drevo* node = new Drevo("Id", "", t.getLine(), t.getColumn());
    if (t.getTokenType() == "ID") {
        node->value = t.getTokenName();
        advance();
    }
    else {
        errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
            "Синтаксическая", "Ожидался идентификатор"));
        panicMode = true;
    }
    return node;
}

Drevo* Parser::parseConst() {
    Token t = currentToken();
    Drevo* node = new Drevo("Const");
    if (currentToken().getTokenType() == "CONST") {
        node->value = currentToken().getTokenName();
        advance();
    }
    else {
        errors.push_back(CompilerError(currentToken().getLine(), currentToken().getColumn(),
            "Синтаксическая", "Ожидалась константа"));
        panicMode = true;
    }
    return node;
}

void Parser::printTree(Drevo* node, ofstream& out, int depth) {
    if (!node) return;
    for (int i = 0; i < depth; ++i) out << "  ";

    out << node->type;
    if (!node->value.empty()) {
        out << " (" << node->value << ")";
    }
    out << "\n";

    for (int i = 0; i < node->children.size(); ++i) {
        printTree(node->children[i], out, depth + 1);
    }
}