#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum tokenID { t1_Tk, t2_Tk, t3_Tk, EOF_Tk, ERROR_Tk };

struct Token{
	tokenID id;
	std::string instance;
	int lineNumber;

	Token(tokenID id = ERROR_Tk,std::string instance = "", int lineNumber = 0)
		:id(id),
		instance(instance),
		lineNumber(lineNumber){}
};
//helper function to get token names
inline std::string getTokenName(tokenID type){
	switch(type){
		case tokenID::t1_Tk: return "t1 Token";
		case tokenID::t2_Tk: return "t2 Token";
		case tokenID::t3_Tk: return "t3 Token";
		case tokenID:: EOF_Tk: return "EOF Token";
		case tokenID::ERROR_Tk: return "ERROR_Tk";
		default: return "ERROR";
	}
}	




#endif
