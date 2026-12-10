#include "semantics.h"
#include <iostream>

static bool checkSemanticsHelper(const std::shared_ptr<Node>& node, symbolTable& table);

bool symbolTable::insert(const std::string& var, int lineNumber){
	if( table.count(var)){
		std::cerr << "ERROR on Line " << lineNumber << ": Redeclaraction of variable " << var << "\n";
		return false;
	}
	table.insert(var);
	return true;
}


bool symbolTable::verify(const std::string& var, int lineNumber){
	if(!table.count(var)){
		std::cerr << "ERROR on Line " << lineNumber << ": Undefined variable " << var << "\n";
		return false;
	}
	return true;
}


void symbolTable::print()const {
	if(table.empty()){
		std::cout << "Symbol Table is empty \n";
		return;
	}
	std::cout << "Symbol Table: " << table.size() << "\n";
	for(const auto& var : table ){
		std::cout << "  " << var << "\n";
	}
}


bool checkSemantics(const std::shared_ptr<Node>& root, symbolTable& table){
	
	return checkSemanticsHelper(root, table);
}

static bool checkSemanticsHelper(const std::shared_ptr<Node>& node, symbolTable& table){
	if(!node){
		return true;
	}

	std::cout << "Debug: visiting node: " << node->nonTerm << "(" << node->value << ")\n";
	if(node->nonTerm == "C"){
		if(node->children.size() >=2 && (node->children[0]->value == "#" || node->children[0]->value == "\"")){
			const auto& variableNode = node->children[1];
			if(variableNode->nonTerm == "t2" && !table.insert(variableNode->value, variableNode->lineNumber)){
				return false;
			}
		}
	} else if(node->nonTerm == "A"){
		if (node->children.size() >= 2 && node->children[0]->value == "\""){
			const auto& variableNode = node->children[1];
			if (variableNode->nonTerm == "t2" && !table.insert(variableNode->value, variableNode->lineNumber)){
				return false;
			}
		}
	}else if(node->nonTerm == "D"){
		if(node->children.size() >= 2 && node->children[0]->value == "$"){
			const auto& variableNode = node->children[1];
			if(variableNode->nonTerm == "t2" && !table.verify(variableNode->value, variableNode->lineNumber)){
				return false;
			}
		}
	}else if(node->nonTerm == "B"){
		for(const auto& child : node->children){
			if(!checkSemanticsHelper(child, table)){
					return false;
					}
				return true;
				}
				}	
	
	for(const auto& child : node->children){
		if(node->nonTerm == "t2"){
			std::cout << "t2 candidate: " << node->value << "\n";
		}
		if(checkSemanticsHelper(child, table)){
			return false;
		}
	}

	return true;
}


