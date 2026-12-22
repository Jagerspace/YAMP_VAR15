#pragma once
#include <string>
#include "MyVector.h"
using namespace std;

struct Drevo {
    string type;
    string value;
    int line;
    int column;
    MyVector<Drevo*> children;
    Drevo(const string& t, const string& v = "", int l = -1, int c = -1)
        : type(t), value(v), line(l), column(c), children() {};
    ~Drevo() {
        for (int i = 0; i < children.size(); ++i) {
            delete children[i];
        }
    }
    void addChild(Drevo* child) {
        children.push_back(child);
    }
};