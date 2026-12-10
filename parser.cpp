#include "parser.h"
#include "token.h"
#include "scanner.h"
#include <iostream>


struct ParserState{
	Token currentToken;
	int lineNumber;
	std::ifstream &file;

	ParserState(std::ifstream &f) : file(f), lineNumber (1) {}
};	


void advance(ParserState &state){
	state.currentToken = scanner(state.file, state.lineNumber);
	std::cout << "scanned Token: " << getTokenName(state.currentToken.id) << " '" << state.currentToken.instance << "' (line " << state.currentToken.lineNumber << ")\n";
	std:: cout << "token: " << getTokenName(state.currentToken.id) << "\"Line: " << state.currentToken.lineNumber << "\n";

}
	

void error(ParserState &state, const std::string &message){
	std::cerr << " Parser error: At line  " << state.currentToken.lineNumber << message << "Found: " << state.currentToken.instance;
	exit(EXIT_FAILURE);

}

void match(ParserState &state, tokenID expected, const std::string &expectedStr = ""){
	std::cout << "DEBUG: MAtching expected ID " <<getTokenName(expected) << " vs actual ID: " <<getTokenName(state.currentToken.id) << "(" <<getTokenName(state.currentToken.id) << ")" << "instance: \"" << state.currentToken.instance << "\n";

	std::cout << "expected instance length: " << expectedStr.length() << "vs acutal length: " << state.currentToken.instance.length() << "\n";
 
	if(state.currentToken.id != expected || (!expectedStr.empty() && state.currentToken.instance != expectedStr)){
		error(state, "ERROR: Expected " + getTokenName(expected) + (expectedStr.empty() ? "" : " '" + expectedStr)); 
	}
	advance(state);
}




std::shared_ptr<Node> B(ParserState &state);    
std::shared_ptr<Node>A(ParserState &state);
// S -> A(B B) 
std::shared_ptr<Node> S(ParserState &state){
	auto node =std::make_shared<Node>("S");

	node->children.push_back(A(state));

	node->children.push_back(std::make_shared<Node>("t1", "(", state.currentToken.lineNumber));
	match(state,t1_Tk, "(");

	node->children.push_back(B(state));	
	node->children.push_back(B(state));

		node->children.push_back(std::make_shared<Node>("t1", ")", state.currentToken.lineNumber));
	match(state, t1_Tk, ")");	
		return node;
}

// A -> " t2 | empty
std::shared_ptr<Node> A(ParserState &state){
	auto node = std::make_shared<Node>("A"); 

	if(state.currentToken.id == t1_Tk && state.currentToken.instance == "\""){
		node->children.push_back(std::make_shared<Node>("t1",state.currentToken.instance, state.currentToken.lineNumber));

		match(state, t1_Tk, "\"");

			if(state.currentToken.id == t2_Tk){
			node->children.push_back(std::make_shared<Node>("t2",state.currentToken.instance, state.currentToken.lineNumber));
		match(state, t2_Tk);
	}else{
		error(state, "Parser Error: Expected t2");
	}
	}else{
		node->children.push_back(std::make_shared<Node>("Empty"));
	}
	return node;
}

// B -> S| C | D | E 
std::shared_ptr<Node> B(ParserState &state){
	auto node = std::make_shared<Node> ("B");
	std::cout << "Debug entered B()\n";
	switch(state.currentToken.id){
		case t1_Tk: {
			if(state.currentToken.instance == "("){
				node->children.push_back(S(state));
						}
						else if(state.currentToken.instance == "#"|| state.currentToken.instance == "!"){
						node->children.push_back(C(state));
						}
						else if(state.currentToken.instance == "$"){
						node->children.push_back(D(state));
							}
						else if(state.currentToken.instance == "'"){
						node->children.push_back(E(state));
							}else{	
						error(state, "Expected (, #, !, $, ' for B rule");
							}
						break;
					}

		case t2_Tk: {
				    node->children.push_back(G(state));
				    break;
						default:
						error(state,"Invalid token for B");
					}
	}
						return node;
						
					}

//C -> # t2 | !F
std::shared_ptr<Node> C(ParserState &state){
	auto node = std::make_shared<Node>("C");

	if(state.currentToken.instance == "#"){
			node->children.push_back(std::make_shared<Node>("tk", "#"));
			match(state, t1_Tk, "#");

			if(state.currentToken.id == t2_Tk){
			node->children.push_back(std::make_shared<Node>("t2", state.currentToken.instance, state.currentToken.lineNumber));
			match(state, t2_Tk);
			}else{
			error(state, "Expected t2");
			}
			}else if (state.currentToken.instance == "!"){
			node->children.push_back(std::make_shared<Node>("t1", "!"));
			match(state, t1_Tk, "!");
			node->children.push_back(F(state));
			}else{
				error(state,"Invalid for C rule");
			}
	return node;
}

//D -> $ F
std::shared_ptr<Node> D(ParserState &state){
	auto node = std::make_shared<Node>("D");

	node->children.push_back(std::make_shared<Node>("t1", "$"));
	match(state, t1_Tk, "$");
	node->children.push_back(F(state));
	return node;
}

//E -> 'FFFB
std::shared_ptr<Node> E(ParserState &state){
	auto node = std::make_shared<Node>("E");

	node->children.push_back(std::make_shared<Node>("Tk", "'"));
	match(state, t1_Tk, "'");

	node->children.push_back(F(state));
	node->children.push_back(F(state));
	node->children.push_back(F(state));
	node->children.push_back(B(state));
	
	return node;
}
// F-> t2 | t3 | &FF
std::shared_ptr<Node> F(ParserState &state){
	auto node = std::make_shared<Node>("F");

	if(state.currentToken.id == t2_Tk){
		node->children.push_back(std::make_shared<Node>("t2", state.currentToken.instance, state.currentToken.lineNumber));
	       match(state, t2_Tk);
	}
	
	else if(state.currentToken.id == t3_Tk){
 		node->children.push_back(std::make_shared<Node>("t3", state.currentToken.instance, state.currentToken.lineNumber));
		match(state, t3_Tk);
	}

	else if(state.currentToken. instance == "&"){
		node->children.push_back(std::make_shared<Node>("t1", "&"));
	        match(state, t1_Tk, "&");
		node->children.push_back(F(state));
		node->children.push_back(F(state));
	}else{
		error(state, "Invalid for F rule");
	}
	return node;
}

// G -> t2 % F
std::shared_ptr<Node> G(ParserState &state){
	auto node = std::make_shared<Node>("G");

	if(state.currentToken.id == t2_Tk){
		node->children.push_back(std::make_shared<Node>("t2", state.currentToken.instance,state.currentToken.lineNumber));
				match(state, t2_Tk);

				if (state.currentToken.instance == "%"){
				node->children.push_back(std::make_shared<Node>("t1", "%"));
				match(state,t1_Tk, "%");

			node->children.push_back(F(state));
			}else{
			error(state, "Invalid for G rule");
		}
	}
	return node;
}

std::shared_ptr<Node> parser(std::ifstream &file){
	ParserState state(file);
	advance(state);

	auto parseTree = S(state);
	match(state, EOF_Tk);
	return parseTree;
}


			



