#include "HashTable.h"

HashTable::HashTable() {}

int HashTable::hashFunc(const string& key) const {
    unsigned int h = 0;
    for (size_t i = 0; i < key.size(); ++i)
        h = (h * 31 + (unsigned char)key[i]) % TABLE_SIZE;
    return (int)h;
}

int HashTable::insert(const string& lexeme, const string& type) {
    int index = hashFunc(lexeme);
    int startIndex = index;

    while (table[index].occupied) {
        if (table[index].lexeme == lexeme)
        {
            return index;
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == startIndex) 
        {
            return -1;
        }
    }
    table[index].lexeme = lexeme;
    table[index].type = type;
    table[index].occupied = true;
    table[index].index = index;
    return index;
}

int HashTable::find(const string& lexeme) const {
    int index = hashFunc(lexeme);
    int startIndex = index;
    while (table[index].occupied) {
        if (table[index].lexeme == lexeme) 
        {
            return index;
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == startIndex) 
        {
            break;
        }
    }
    return -1;
}