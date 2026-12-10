#include "codeGeneration.h"
#include "token.h"
#include "node.h"
static int labelCounter = 0;
static int tempCounter = 0;
static std::unordered_map<std::string, std::string> varMap;

//to create a new label
std::string newLabel(){
	return "L" +std::to_string(labelCounter++);
}
//to create a new temp variable
std::string newTemp(){
	return "Temp" + std::to_string(tempCounter++);
}

//To take a number and decide wheter or not it is positive or negative
int convertNum(const std::string& val){
	if(val.empty()){
		return 0;
	}
	char sign = val[0];
	std::string digits = val.substr(1);
	int num = std::stoi(digits);
	if(islower(sign)){
	return -num;
	}
	return num;
}
//Prints out each instruction
void print(std::ostream& out, const std::string& instruction, const std::string& arg){
	out << instruction << " " << arg << std::endl;
}



void generateCode(const std::shared_ptr<Node>& node, std::ostream& out){
	if(!node){
		return;
	}

	if(node->nonTerm =="S"){
		generateCode(node->children[0], out);
		generateCode(node->children[2], out);
		generateCode(node->children[3], out);
	}
	else if(node->nonTerm == "A"){
			if(node->children.size() == 2){
			std::string variable = node->children[1]->value;
			if(!varMap.count(variable)){
				varMap[variable] = "0";
				print(out,"LOAD", "0");
				print(out,"STORE", variable);
				}
			}
	}
	else if(node->nonTerm == "B"){
		generateCode(node->children[0], out);
	}

			else if(node->nonTerm == "C"){ 		//C -> # t2, meaning to read in a value
				if(node->children[0]->value == "#"){
					std::string variable = node->children[1]->value;
					varMap[variable] = "0";
					print(out, "READ", variable);
					print(out, "STORE", variable);
				}else{				//C -> ! F which is meant to negate
					std::string variable = node->children[1]->value;	
					generateCode(node->children[1], out);
					print(out, "MULT", "-1");
					print(out, "STORE", variable);
				}
			}
	else if(node->nonTerm == "D"){		// D -> $ F which is meant to print
		auto fnode = node->children[1];
		if(fnode->children.size() == 1){
			std::string val = fnode->children[0]->value;
			print(out, "WRITE", val);
		}else{
		generateCode(fnode, out);
		print(out, "WRITE");
	
		}
	}
	else if(node->nonTerm == "E"){		//E -> ' F F F B
		std::string Lstart = newLabel();
		std::string Lend = newLabel();
		
		generateCode(node->children[1],out);

		std::string t1 = newTemp();
		print(out, "STORE", t1);

		generateCode(node->children[2], out);
		print(out, "SUB", t1);
		print(out, "BRPOS", Lend);		//If the first F > the second F, then it should repeat as many as the third F

		generateCode(node->children[3], out);
		print(out, "BRNEG", Lend);
		std::string t2 = newTemp();
		print(out,"STORE", t2);

		print(out, Lstart + ":");		//Loop
		generateCode(node->children[4], out);
		print(out, "LOAD", t2);
		print(out, "SUB", "1");
		print(out, "STORE", t2);
		print(out, "BRPOS", Lstart);
		print(out, Lend + ":");
	}
	else if(node->nonTerm == "F"){
		if(node->children.size() == 1){		//F -> t2 | t3
			std::string raw = node->children[0]->value;
			int value = convertNum(raw);
			if(!varMap.count(raw)){
				varMap[raw] = std::to_string(value);
			}

			print(out, "LOAD", raw);
		}else{					//F -> & F F which adds the two
			generateCode(node->children[1], out);
			std::string t = newTemp();
			print(out, "STORE", t);
			generateCode(node->children[2], out);
			print(out, "ADD", t);
		}
	}
	else if(node->nonTerm == "G"){		//G -> t2 % F which is meant to Store 
		std::string var = node->children[0]->value;
		generateCode(node->children[2], out);
		print(out, "STORE", var);
	}
}

//This is for the last instructions and ending of the assembly project
void stop(std::ostream& out){
	print(out, "STOP"," 0");
	for(const auto& entry : varMap){
		out << entry.first << " " << entry.second << std::endl;
	}
	for(int i = 0;i < tempCounter; i++){
		out << "T" << i << " 0" << std::endl;
	}
}
