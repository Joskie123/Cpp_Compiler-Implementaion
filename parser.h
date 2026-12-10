#ifndef PARSER_H
#define PARSER_H

#include "node.h"
#include <memory>
#include <fstream>

std::shared_ptr<Node> parser(std::ifstream &file);

std::shared_ptr<Node> A(struct ParserState &state);
std::shared_ptr<Node> B(struct ParserState &state);
std::shared_ptr<Node> C(struct ParserState &state);
std::shared_ptr<Node> D(struct ParserState &state);
std::shared_ptr<Node> E(struct ParserState &state);
std::shared_ptr<Node> F(struct ParserState &state);
std::shared_ptr<Node> G(struct ParserState &state);

#endif
