#include <fstream>
#include <iostream>
#include "testScanner.h"
#include "parser.h"
#include "testTree.h"
#include <exception>
#include "semantics.h"
#include "codeGeneration.h"

int main(int argc, char* argv[]){
	std::ifstream file(argv[1]);
	if(!file){
		std::cout << "Error. File not found" << "\n";
		return 1;
	}

	
		auto parseTree = parser(file);
		

		std::ofstream asmFile("output.asm");
		generateCode(parseTree, asmFile);
		stop(asmFile);
		
	file.close();
	return 0;
}

