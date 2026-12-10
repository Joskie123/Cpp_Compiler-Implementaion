#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>
#include <memory>

struct Node{
	std::string nonTerm;

	std::string value;

	int lineNumber;

	std::vector<std::shared_ptr<Node>> children;

	Node(const std::string& nonT, const std::string& val = "", int line = 0) : nonTerm(nonT), value(val), lineNumber(line)
	{}
};

#endif
