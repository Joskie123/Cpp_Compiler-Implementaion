#include "testTree.h"
#include <iostream>
//Helper function to help with recursion
static void printTreeHelper(std::shared_ptr<Node> node, int level){
	if(node == nullptr){
		return;
		}
	std::cout << std::string (level * 4,' ')<< node->nonTerm;
	if(!node->value.empty()){
		std::cout << " " << node->value;
	}
	std::cout << "\n";

	for(const auto& child : node->children){
		printTreeHelper(child, level +1);
	}
}

void printTree(std::shared_ptr<Node> root, int level){
	printTreeHelper(root, 0);
}

