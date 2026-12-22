#pragma once
#include <string>
#include "MyVector.h"
using namespace std;

struct Drevo {
    string type;
    string value;
    MyVector<Drevo*> children;
    Drevo(const string& t, const string& v = "") : type(t), value(v), children() {}
    ~Drevo() {
        for (int i = 0; i < children.size(); ++i) {
            delete children[i];
        }
    }
    void addChild(Drevo* child) {
        children.push_back(child);
    }
};