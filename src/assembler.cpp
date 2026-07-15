#include <iostream>
#include <fstream>
#include <bitset>
#include <cctype>
#include <unordered_map>

#include "parser.hpp"
#include "translator.hpp"
	
static std::unordered_map<std::string, int> symbols = {{"R0", 0}, {"R1", 1}, {"R2", 2}, {"R3", 3}, {"R4", 4}, {"R5", 5}, {"R6", 6},
	{"R7", 7}, {"R8", 8}, {"R9", 9}, {"R10", 10}, {"R11", 11}, {"R12", 12}, {"R13", 13}, {"R14", 14}, {"R15", 15},
	{"SP", 0}, {"LCL", 1}, {"ARG", 2}, {"THIS", 3}, {"THAT", 4}, {"SCREEN", 16384}, {"KBD", 24576}
};


static std::string ExtractName(std::string input)
{
	char periodIndex = input.find('.');
	if (periodIndex == std::string::npos) { return input; }

	return input.substr(0, periodIndex);
}

static void ProcessLabels(Parser& parser)
{
	InstructionType currentInstructionType = parser.GetInstructionType();
	int currentLine = 0;

	while (parser.HasMoreLines())
	{
		parser.Advance();
		currentInstructionType = parser.GetInstructionType();

		switch (currentInstructionType)
		{
		case InstructionType::A_INSTRUCTION:
			currentLine++;
			break;
		case InstructionType::C_INSTRUCTION:
			currentLine++;
			break;
		case InstructionType::L_INSTRUCTION:
			symbols[parser.ParseSymbol()] = currentLine;
			break;
		}
	}
}

int main(int argc, char* argv[])
{
	if (argc <= 1) { return 1; }
	
	Parser parser(argv[1]);
	ProcessLabels(parser);
	parser.Reset();
	Translator translator;

	std::string outputFileName = ExtractName(argv[1]).append(".hack");
	std::ofstream outputFile(outputFileName, std::ios::trunc);

	InstructionType currentInstructionType = parser.GetInstructionType();
	int availableAddress = 16;
	bool wroteToFile = false;
	std::string binaryResult = "";

	while (parser.HasMoreLines())
	{
		if (wroteToFile) { outputFile << "\n"; }
		wroteToFile = false;

		parser.Advance();
		currentInstructionType = parser.GetInstructionType();
		switch (currentInstructionType)
		{
		case InstructionType::A_INSTRUCTION:
			//std::cout << "A Instruction: " << parser.ParseSymbol() << std::endl;
			binaryResult = "0";
			{
			std::string currentSymbol = parser.ParseSymbol();
			int symbolAsInt = -1;

			if (isdigit(currentSymbol[0])) 
			{ 
				symbolAsInt = std::stoi(currentSymbol);
			}
			else if (symbols.find(currentSymbol) == symbols.end())
			{
				symbols[currentSymbol] = availableAddress;
				symbolAsInt = availableAddress;
				availableAddress++;
			}
			else
			{
				symbolAsInt = symbols[currentSymbol];
			}
			binaryResult.append(std::bitset<15>(symbolAsInt).to_string());
			}

			outputFile << binaryResult;
			wroteToFile = true;
			break;
		case InstructionType::C_INSTRUCTION:
			//std::cout << "C Instruction: Dest = " << translator.TranslateDest(parser.ParseDest()) << " Comp = " << translator.TranslateComp(parser.ParseComp()) << " Jump = " << translator.TranslateJump(parser.ParseJump()) << std::endl;
			binaryResult = "111";
			binaryResult.append(translator.TranslateComp(parser.ParseComp()));
			binaryResult.append(translator.TranslateDest(parser.ParseDest()));
			binaryResult.append(translator.TranslateJump(parser.ParseJump()));

			outputFile << binaryResult;
			wroteToFile = true;
			break;
		}
	}
}
