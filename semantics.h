#ifndef SEMANTICS_H
#define SEMANTICS_H

#include "node.h"
#include <string>
#include <unordered_set>

class symbolTable{
	public:
		bool insert(const std::string& var, int lineNumber);

		bool verify(const std::string& var, int lineNumber);

		void print()const;
	

	private: 
		std::unordered_set<std::string> table;
};

bool checkSemantics(const std::shared_ptr<Node>& root, symbolTable& table);




#endif 
