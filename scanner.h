#ifndef SCANNER_H
#define SCANNER_H

#include "token.h"
#include <fstream>


void readFile(std::ifstream& in);
Token scanner(std::ifstream &file, int &lineNumber);



#endif
