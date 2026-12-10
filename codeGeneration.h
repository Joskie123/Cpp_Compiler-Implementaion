#ifndef CODEGENERATION_H
#define CODEGENERATION_H
#include "node.h"
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include "token.h"
void generateCode(const std::shared_ptr<Node>& node , std::ostream& out);
void print(std::ostream& out, const std::string& instruction, const std::string& arg = "");
std::string newTemp();
std::string newLabel();

int convertNum(const Token& t);
void stop(std::ostream& out);

#endif
