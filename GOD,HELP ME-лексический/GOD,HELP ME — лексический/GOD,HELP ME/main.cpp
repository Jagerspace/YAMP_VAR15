#include <iostream>
#include <fstream>
#include <string>
#include "Lexer.h"
#include "HashTable.h"
using namespace std;

static bool readFile(const std::string& path, std::string& out) {
    ifstream f(path);
    if (!f.is_open()) {
        return false;
    }
    string line;
    bool first = true;
    while (getline(f, line)) {
        if (!first) 
        {
            out += '\n';
        }
        out += line;
        first = false;
    }
    return true;
}

int main() {
    string source;
    if (!readFile("input.txt", source)) {
        cerr << "Не удалось открыть input.txt\n";
        return 1;
    }

    HashTable ht;
    Lexer lexer(source, &ht);

    MyVector<Token> tokens;
    while (true) {
        Token t = lexer.getNextToken();
        tokens.push_back(t);
        if (t.getTokenType() == "EOF") 
        {
            break;
        }
    }

    ofstream out("output.txt");
    out << "===== ТОКЕНЫ =====\n";
    out << "Тип |\t Лексема |\t Строка |\t Позиция |\t Хеш-индекс\n";
    out << "-----------------------------------------------\n";
    for (int i = 0; i < tokens.size(); ++i) {
        out << tokens[i].getTokenType() << '\t' << " | "
            << tokens[i].getTokenName() << '\t' << " | "
            << tokens[i].getLine() << '\t' << " | "
            << tokens[i].getColumn() << '\t' << " | "
            << tokens[i].getHashIndex() << "\n";
    }

    out << "\n===== ХЕШ-ТАБЛИЦА =====\n";
    out << "Тип | Лексема | Индекс\n";
    out << "----------------------\n";
    for (int i = 0; i < ht.getCount(); ++i) {
        const HashTable::Entry& e = ht.get(i);
        if (e.occupied)
        {
            out << e.type << " | " << '\t' << e.lexeme << " | " << '\t' << i << "\n";
        }
    }

    out << "\n===== ОШИБКИ =====\n";
    const MyVector<Token>& errs = lexer.getErrors();
    if (errs.size() == 0) 
    {
        out << "Ошибок нет.\n";
    }
    else {
        for (int i = 0; i < errs.size(); ++i) {
            out << "[Строка " << errs[i].getLine()
                << ", Позиция " << errs[i].getColumn() << "] "
                << errs[i].getTokenName() << "\n";
        }
    }

    out.close();
    cout << "Uspeshno";
    return 0;
}