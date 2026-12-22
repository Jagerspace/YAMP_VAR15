#pragma once
#include <string>
using namespace std;

struct CompilerError {
    int         line;
    int         column;
    string      stage;
    string      message;

    CompilerError() : line(0), column(0), stage(""), message("") {}

    CompilerError(int l, int c, const string& s, const string& m)
        : line(l), column(c), stage(s), message(m) {}
};