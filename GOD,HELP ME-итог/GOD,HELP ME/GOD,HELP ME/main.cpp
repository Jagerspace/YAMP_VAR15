#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "Lexer.h"
#include "HashTable.h"
#include "Parser.h"
#include "Sematic.h"
using namespace std;

static bool readFile(const string& path, string& out) {
    ifstream f(path);
    if (!f.is_open()) return false;
    string line;
    bool first = true;
    while (getline(f, line)) {
        if (!first) out += '\n';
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

    Parser parser(&lexer);
    Drevo* tree = parser.parse();

    Sematic sem(tree);
    sem.analyze();

    ofstream out("output.txt");
    out << "===== ХЕШ-ТАБЛИЦА =====\n";
    out << left << setw(15) << "Тип" << "| " << setw(22) << "Лексема" << "| " << "Индекс\n\n";
    for (int i = 0; i < ht.getCount(); ++i) {
        const HashTable::Entry& e = ht.get(i);
        if (e.occupied) {
            out << left << setw(12) << e.type << "| " << setw(15) << e.lexeme << "| " << e.index << "\n";
        }
    }
    out << "\n===== ДЕРЕВО РАЗБОРА =====\n";
    parser.printTree(tree, out);

    sem.printPostfixToFile(out);

    sem.printSymbolTable(out);

    out << "\n===== ОШИБКИ =====\n";
    const MyVector<CompilerError>& lexErrs = lexer.getErrors();
    const MyVector<CompilerError>& synErrs = parser.getErrors();
    const MyVector<CompilerError>& semErrs = sem.getErrors();


    bool hasErrors = false;
    for (int i = 0; i < lexErrs.size(); ++i) {
        out << "[" << lexErrs[i].stage << " | Строка " << lexErrs[i].line
            << ", Позиция " << lexErrs[i].column << "] "
            << lexErrs[i].message << "\n";
        hasErrors = true;
    }
    for (int i = 0; i < synErrs.size(); ++i) {
        out << "[" << synErrs[i].stage << " | Строка " << synErrs[i].line
            << ", Позиция " << synErrs[i].column << "] "
            << synErrs[i].message << "\n";
        hasErrors = true;
    }
    for (int i = 0; i < semErrs.size(); ++i) {
        out << "[" << semErrs[i].stage << " | Строка " << semErrs[i].line
            << ", Позиция " << semErrs[i].column << "] "
            << semErrs[i].message << "\n";
        hasErrors = true;
    }

    if (!hasErrors) out << "Ошибок нет.\n";

    delete tree;
    out.close();
    cout << "Uspeshno\n";
    return 0;
}