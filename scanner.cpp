#include "scanner.h"
#include <iostream>
#include <iostream>
#include <cctype>


const int fsaTable[6][6] = {
//	+   d  l   ws oth   eof
	{0, 5, 1, -1, 1004, 3},
	{-2, 2, -2, -2, -2, -2},
	{1003, 1003, 1003, 1003, 1003, 1003},
	{3, 4, 3, 4, 3, 3},
	{1002, 1002, 1002, 4, 1002, 1002},
	{1001, 1001, 1001, 1001, 1001, 1001}
};

int getChar(char c){
	if(c == '+') return 0;
	if(isdigit(c)) return 1;
	if(isupper(c) || islower(c)) return 2;
	if(isspace(c)) return 3;
	if(c >= 33 && c<=41) return 4;
	return -1;
}
tokenID getToken(int state){
	switch(state){
		case 1001: return tokenID::t2_Tk;
		case 1002: return tokenID::t3_Tk;
		case 1003: return tokenID::t3_Tk;
		case 1004: return tokenID::t1_Tk;
		default: return tokenID::ERROR_Tk;
	}
}	
Token scanner(std::ifstream &file, int &lineNumber){
	Token token(tokenID::ERROR_Tk, "", lineNumber);
	std::string tokenString;
	char nextChar;
	int state = 0;

	// should skip Whitespaces
	while (file.get(nextChar) && !file.eof()){
		if(isspace(nextChar)){
		
			if(!tokenString.empty()){
				token.id = getToken(state);
				token.instance = tokenString;
				token.lineNumber = lineNumber;
				return token;
		}
			
			if(nextChar == '\n'){
				++lineNumber;
			}
			continue;
		}
		
		int character = getChar(nextChar);
		
		if(character == -1){
			std::cout << "invalid character: " << nextChar << std::endl;
			return Token(tokenID::ERROR_Tk,std::string(1, nextChar), lineNumber);
					}
					
		int nextState = fsaTable[state][character];
	
		

		if(nextState < 0){
		
		return Token(tokenID::ERROR_Tk, tokenString + nextChar, lineNumber);
		}
		//update string and state
		tokenString += nextChar;
		state = nextState;

		//shows token when it reaches the final state
		if (nextState >= 1000){
			token.id = getToken(nextState);
			token.instance = tokenString;
			token.lineNumber = lineNumber;

			state = 0;
			tokenString = "";
			
			return token;
		}

	}
		
		
		if(file.eof()){
				if(!tokenString.empty()){
					token.id = getToken(state);
					token.instance = tokenString;
					token.lineNumber = lineNumber;
					return token;
				}

				return Token(tokenID::EOF_Tk, "", lineNumber);
}
}



