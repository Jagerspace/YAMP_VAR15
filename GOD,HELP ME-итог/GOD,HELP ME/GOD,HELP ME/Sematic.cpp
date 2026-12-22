#include "Sematic.h"
#include <iostream>

using namespace std;

Sematic::Sematic(Drevo* t) : tree(t), labelCounter(0) {}

void Sematic::analyze() {
    if (!tree) return;
    collectDeclarations(tree);
    checkProgramName(tree);
    checkAssignments(tree);
}

void Sematic::collectDeclarations(Drevo* node) {
    if (!node) return;

    if (node->type == "Descriptions") {
        for (int i = 0; i < node->children.size(); ++i) {
            Drevo* descr = node->children[i];
            if (descr->type == "Descr") {
                string type = "";
                if (descr->children.size() > 0 && descr->children[0]->type == "Type") {
                    type = descr->children[0]->value;
                }
                if (descr->children.size() > 1 && descr->children[1]->type == "VarList") {
                    Drevo* varList = descr->children[1];
                    for (int j = 0; j < varList->children.size(); ++j) {
                        Drevo* idNode = varList->children[j];
                        if (idNode->type == "Id") {
                            if (!symbols.add(idNode->value, type)) {
                                errors.push_back(CompilerError(
                                    -1, -1, "Семантическая",
                                    "Повторное объявление переменной: '" + idNode->value + "'"
                                ));
                            }
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < node->children.size(); ++i) {
        collectDeclarations(node->children[i]);
    }
}

void Sematic::checkProgramName(Drevo* node) {
    if (!node || node->type != "Program") return;

    string beginName = "";
    string endName = "";

    for (int i = 0; i < node->children.size(); ++i) {
        Drevo* child = node->children[i];
        if (child->type == "Begin") {
            if (child->children.size() > 0 && child->children[0]->type == "Id") {
                beginName = child->children[0]->value;
            }
        }
        else if (child->type == "End") {
            if (child->children.size() > 0 && child->children[0]->type == "Id") {
                endName = child->children[0]->value;
            }
        }
    }

    if (beginName != endName) {
        errors.push_back(CompilerError(
            -1, -1, "Семантическая",
            "Имя программы в начале ('" + beginName + "') не совпадает с именем в конце ('" + endName + "')"
        ));
    }
}

void Sematic::checkAssignments(Drevo* node) {
    if (!node) return;

    if (node->type == "Op") {
        if (node->children.size() >= 2) {
            Drevo* idNode = node->children[0];
            if (idNode->type == "Id") {
                if (!symbols.isDeclared(idNode->value)) {
                    errors.push_back(CompilerError(
                        idNode->line, idNode->column, "Семантическая",
                        "Переменная не объявлена: '" + idNode->value + "'"
                    ));
                }
            }
            if (node->children.size() > 1 && node->children[1]->type == "Expr") {
                checkIdsInExpr(node->children[1]);
            }
        }
    }
    else if (node->type == "Condition") {
        for (int i = 0; i < node->children.size(); ++i) {
            if (node->children[i]->type == "Expr") {
                checkIdsInExpr(node->children[i]);
            }
        }
    }

    for (int i = 0; i < node->children.size(); ++i) {
        checkAssignments(node->children[i]);
    }
}

void Sematic::checkIdsInExpr(Drevo* node) {
    if (!node) return;

    if (node->type == "Id") {
        if (!symbols.isDeclared(node->value)) {
            errors.push_back(CompilerError(
                node->line, node->column, "Семантическая",
                "Переменная не объявлена: '" + node->value + "'"
            ));
        }
    }

    for (int i = 0; i < node->children.size(); ++i) {
        checkIdsInExpr(node->children[i]);
    }
}


void Sematic::printExprPostfix(Drevo* node, ofstream& out) {
    if (!node) return;

    if (node->type == "Expr") {
        if (node->children.size() > 0) {
            printExprPostfix(node->children[0], out);
            for (int i = 1; i < node->children.size(); ++i) {
                Drevo* opNode = node->children[i];
                if (opNode->type == "ExprOp") {
                    if (opNode->children.size() > 0) {
                        printExprPostfix(opNode->children[0], out);
                    }
                    out << opNode->value << " ";
                }
            }
        }
    }
    else if (node->type == "SimpleExpr") {
        if (node->children.size() > 0) {
            printExprPostfix(node->children[0], out);
        }
    }
    else if (node->type == "Id" || node->type == "Const") {
        out << node->value << " ";
    }
}

void Sematic::printIndent(ofstream& out, int indent) {
    for (int i = 0; i < indent; ++i) out << "  ";
}

void Sematic::printConditionPostfix(Drevo* node, ofstream& out) {
    if (!node || node->type != "Condition") return;
    if (node->children.size() >= 3) {
        printExprPostfix(node->children[0], out);
        printExprPostfix(node->children[2], out);
        out << node->children[1]->value << " ";
    }
}

void Sematic::printPostfixFull(Drevo* node, ofstream& out, int indent) {
    if (!node) return;

    if (node->type == "Program") {
        for (int i = 0; i < node->children.size(); ++i)
            printPostfixFull(node->children[i], out, indent);
        return;
    }

    if (node->type == "Begin") {
        printIndent(out, indent);
        if (node->children.size() > 0) out << node->children[0]->value << " ";
        out << "PROGRAM\n";
        return;
    }

    if (node->type == "Descriptions") {
        for (int i = 0; i < node->children.size(); ++i)
            printPostfixFull(node->children[i], out, indent);
        return;
    }

    if (node->type == "Descr") {
        printIndent(out, indent);
        if (node->children.size() >= 2) {
            Drevo* typeNode = node->children[0];
            Drevo* varListNode = node->children[1];
            if (varListNode->type == "VarList") {
                for (int i = 0; i < varListNode->children.size(); ++i)
                    out << varListNode->children[i]->value << " ";
            }
            if (typeNode->type == "Type")
                out << typeNode->value << " DECL\n";
        }
        return;
    }

    if (node->type == "Operators") {
        for (int i = 0; i < node->children.size(); ++i)
            printPostfixFull(node->children[i], out, indent);
        return;
    }

    if (node->type == "Op") {
        if (node->children.size() >= 2 &&
            node->children[0]->type == "Id" &&
            node->children[1]->type == "Expr") {
            printIndent(out, indent);
            out << node->children[0]->value << " ";
            printExprPostfix(node->children[1], out);
            out << "=\n";
            return;
        }
        for (int i = 0; i < node->children.size(); ++i)
            printPostfixFull(node->children[i], out, indent);
        return;
    }

    if (node->type == "If") {
        Drevo* cond = nullptr;
        Drevo* thenBlock = nullptr;
        Drevo* elseBlock = nullptr;

        for (int i = 0; i < node->children.size(); ++i) {
            if (node->children[i]->type == "Condition") cond = node->children[i];
            else if (node->children[i]->type == "ThenBlock") thenBlock = node->children[i];
            else if (node->children[i]->type == "ElseBlock") elseBlock = node->children[i];
        }

        printIndent(out, indent);
        if (cond) printConditionPostfix(cond, out);

        int m1 = ++labelCounter;
        out << "m" << m1 << " JL\n";

        if (thenBlock) {
            for (int i = 0; i < thenBlock->children.size(); ++i)
                printPostfixFull(thenBlock->children[i], out, indent + 1);
        }

        if (elseBlock) {
            int m2 = ++labelCounter;
            printIndent(out, indent); out << "m" << m2 << " JMP\n";
            printIndent(out, indent); out << "m" << m1 << " DECL\n";

            for (int i = 0; i < elseBlock->children.size(); ++i)
                printPostfixFull(elseBlock->children[i], out, indent + 1);

            printIndent(out, indent); out << "m" << m2 << " DECL\n";
        }
        else {
            printIndent(out, indent); out << "m" << m1 << " DECL\n";
        }
        return;
    }

    if (node->type == "End") {
        printIndent(out, indent);
        if (node->children.size() > 0) out << node->children[0]->value << " ";
        out << "END\n";
        return;
    }

    for (int i = 0; i < node->children.size(); ++i)
        printPostfixFull(node->children[i], out, indent);
}

void Sematic::printPostfixOld(Drevo* node, ofstream& out) {
    if (!node) return;

    if (node->type == "Op") {
        if (node->children.size() >= 2 &&
            node->children[0]->type == "Id" &&
            node->children[1]->type == "Expr") {
            out << node->children[0]->value << " ";
            printExprPostfix(node->children[1], out);
            out << "= ";
            return;
        }
        for (int i = 0; i < node->children.size(); ++i)
            printPostfixOld(node->children[i], out);
        return;
    }
    else if (node->type == "If") {
        out << "IF ";
        printPostfixOld(node->children[0], out);
        int m1 = ++labelCounter;
        int m2 = ++labelCounter;
        out << "m" << m1 << " JL ";
        if (node->children.size() > 1) printPostfixOld(node->children[1], out);
        out << "m" << m2 << " JMP ";
        out << "m" << m1 << " DECL ";
        if (node->children.size() > 2) printPostfixOld(node->children[2], out);
        out << "m" << m2 << " DECL ";
        return;
    }
    else if (node->type == "Condition") {
        if (node->children.size() >= 3) {
            printExprPostfix(node->children[0], out);
            printExprPostfix(node->children[2], out);
            out << node->children[1]->value << " ";
        }
        return;
    }

    for (int i = 0; i < node->children.size(); ++i)
        printPostfixOld(node->children[i], out);
}

void Sematic::printPostfixToFile(ofstream& out) {
    out << "\n===== ПОСТФИКСНАЯ ЗАПИСЬ (ОПН) =====\n";
    if (!tree) return;

    labelCounter = 0; 

    printPostfixFull(tree, out, 0);   //полная многострочная
    printPostfixOld(tree, out);     //старая однострочная

    out << "\n";
}

void Sematic::printSymbolTable(ofstream& out) const {
    symbols.print(out);
}