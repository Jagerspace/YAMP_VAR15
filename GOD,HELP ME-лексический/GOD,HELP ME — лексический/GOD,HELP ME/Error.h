#pragma once
#include <string>
using namespace std;

struct LexError {
    int         line;
    int         column;
    string message;
    LexError(int l, int c, const string& m) : line(l), column(c), message(m) {}
};