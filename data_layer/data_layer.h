#ifndef DATA_LAYER_H
#define DATA_LAYER_H

#include "sqlite3.h"

class Data {
public:
    Data(); // constructor
    ~Data(); // destructor
    void printTestData(); // Simulates printing of test data
    sqlite3* db;
};

#endif // DATA_LAYER_HXX