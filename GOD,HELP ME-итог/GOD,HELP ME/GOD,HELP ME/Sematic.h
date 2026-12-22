#pragma once
#include <fstream>
#include "Drevo.h"
#include "Error.h"
#include "SymbolTable.h"
#include "MyVector.h"
using namespace std;

class Sematic {
private:
    Drevo* tree;
    SymbolTable symbols;
    MyVector<CompilerError> errors;
    int labelCounter;

    void collectDeclarations(Drevo* node);
    void checkAssignments(Drevo* node);
    void checkProgramName(Drevo* node);
    void checkIdsInExpr(Drevo* node);

    void printExprPostfix(Drevo* node, ofstream& out);
    void printPostfixFull(Drevo* node, ofstream& out, int indent = 0);
    void printIndent(ofstream& out, int indent);
    void printConditionPostfix(Drevo* node, ofstream& out);

    void printPostfixOld(Drevo* node, ofstream& out);

public:
    Sematic(Drevo* t);
    void analyze();
    const MyVector<CompilerError>& getErrors() const { return errors; }

    void printSymbolTable(ofstream& out) const;
    void printPostfixToFile(ofstream& out);
};