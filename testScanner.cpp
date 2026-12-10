#include "testScanner.h"
#include "token.h"
#include "scanner.h"
#include <iostream>

void testScanner(std::ifstream &file){
	int lineNumber = 1;
	

	while(true){
		Token token = scanner(file, lineNumber);

		std::cout << getTokenName(token.id) << " " << token.instance << " " << token.lineNumber << std::endl;

		if(token.id == tokenID::EOF_Tk){
			break;
		}
		if(token.id == tokenID::ERROR_Tk){
			std::cerr << "Scanner error: Invalid Token :" << token.instance << "at line: " << token.lineNumber << std::endl;
			break;
		}
	}
}
			
