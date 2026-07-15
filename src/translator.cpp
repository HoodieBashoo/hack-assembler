#include "translator.hpp"

std::unordered_map<std::string, std::string> destCodes = {
	{"null", "000"},
	{"M", "001"},
	{"D", "010"},
	{"DM", "011"},
	{"MD", "011"},
	{"A", "100"},
	{"AM", "101"},
	{"AD", "110"},
	{"ADM", "111"}
};
std::unordered_map<std::string, std::string> compCodes0 = {
	{"0", "101010"},
	{"1", "111111"},
	{"-1", "111010"},
	{"D", "001100"},
	{"A", "110000"},
	{"!D", "001101"},
	{"!A", "110001"},
	{"-D", "001111"},
	{"-A", "110011"},
	{"D+1", "011111"},
	{"A+1", "110111"},
	{"D-1", "001110"},
	{"A-1", "110010"},
	{"D+A", "000010"},
	{"D-A", "010011"},
	{"A-D", "000111"},
	{"D&A", "000000"},
	{"D|A", "010101"}
};
std::unordered_map<std::string, std::string> compCodes1 = {
	{"M", "110000"},
	{"!M", "110001"},
	{"-M", "110011"},
	{"M+1", "110111"},
	{"M-1", "110010"},
	{"D+M", "000010"},
	{"D-M", "010011"},
	{"M-D", "000111"},
	{"D&M", "000000"},
	{"D|M", "010101"}
};
std::unordered_map<std::string, std::string> jumpCodes = {
	{"null", "000"},
	{"JGT", "001"},
	{"JEQ", "010"},
	{"JGE", "011"},
	{"JLT", "100"},
	{"JNE", "101"},
	{"JLE", "110"},
	{"JMP", "111"}
};

std::string Translator::TranslateDest(std::string input) const
{
	return destCodes[input];
}

std::string Translator::TranslateComp(std::string input) const
{
	std::string result = "";

	if (compCodes0.find(input) != compCodes0.end()) 
	{ 
		result = compCodes0[input]; 
		result.insert(0, "0");
	}
	else 
	{ 
		result = compCodes1[input]; 
		result.insert(0, "1");
	}

	return result;
}

std::string Translator::TranslateJump(std::string input) const
{
	return jumpCodes[input];
}
