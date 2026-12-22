#pragma once
#include <string>
using namespace std;

class Token
{
private:
    string token_name;   
    string token_type;   
    int    line;         
    int    column;       
    int    hashIndex;

public:
    Token()
    {
        this->token_name = "";
        this->token_type = "";
        this->line = 0;
        this->column = 0;
        this->hashIndex = -1;
    }

    Token(const string& tokenName, const string& tokenType,
        int ln = 0, int col = 0, int hi = -1)
    {
        this->token_name = tokenName;
        this->token_type = tokenType;
        this->line = ln;
        this->column = col;
        this->hashIndex = hi;
    }

    string getTokenName() const { return this->token_name; }
    string getTokenType() const { return this->token_type; }
    int    getLine()      const { return this->line; }
    int    getColumn()    const { return this->column; }
    int    getHashIndex() const { return this->hashIndex; }

    void setTokenName(const string& newName) { this->token_name = newName; }
    void setTokenType(const string& newType) { this->token_type = newType; }
    void setLine(int ln) { this->line = ln; }
    void setColumn(int col) { this->column = col; }
    void setHashIndex(int hi) { this->hashIndex = hi; }
};