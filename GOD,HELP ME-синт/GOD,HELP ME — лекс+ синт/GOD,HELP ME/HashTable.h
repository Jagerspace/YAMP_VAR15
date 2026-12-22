#pragma once
#include <string>
using namespace std;

class HashTable {
public:
    static const int TABLE_SIZE = 512;

    struct Entry {
        string lexeme;
        string type;
        bool   occupied;
        int index = -1;
        Entry() : type(""), occupied(false) {}
    };

private:
    Entry table[TABLE_SIZE];
    int hashFunc(const string& key) const;

public:
    HashTable();

    int insert(const string& lexeme, const string& type);
    int find(const string& lexeme) const;                 

    const Entry& get(int index) const { return table[index]; }
    int getCount() const { return TABLE_SIZE; }
};