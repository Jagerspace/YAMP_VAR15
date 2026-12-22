#pragma once
#include <string>
#include <fstream>
#include <iomanip>
#include "MyVector.h"
using namespace std;

struct Symbol {
    string name;
    string type;
    bool declared;

    Symbol() : name(""), type(""), declared(false) {}
    Symbol(const string& n, const string& t) : name(n), type(t), declared(true) {}
};

class SymbolTable {
private:
    MyVector<Symbol> symbols;

public:
    bool add(const string& name, const string& type) {
        if (find(name) != -1) {
            return false; 
        }
        symbols.push_back(Symbol(name, type));
        return true;
    }

    int find(const string& name) const {
        for (int i = 0; i < symbols.size(); ++i) {
            if (symbols[i].name == name) {
                return i;
            }
        }
        return -1;
    }

    bool isDeclared(const string& name) const {
        return find(name) != -1;
    }

    void print(ofstream& out) const {
        out << "===== ТАБЛИЦА СИМВОЛОВ =====\n";
        out << left << setw(15) << "Имя" << "| " << setw(15) << "Тип" << "\n\n";
        for (int i = 0; i < symbols.size(); ++i) {
            out << left << setw(12) << symbols[i].name << "| " << setw(12) << symbols[i].type << "\n";
        }
    }

    int size() const { return symbols.size(); }
    const Symbol& get(int i) const { return symbols[i]; }
};
