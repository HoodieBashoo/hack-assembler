#include <iostream>
#include <bitset>
#include <fstream>

#include "parser.hpp"
#include "translator.hpp"

static std::string ExtractName(std::string input)
{
	char periodIndex = input.find('.');
	if (periodIndex == std::string::npos) { return input; }

	return input.substr(0, periodIndex);
}

int main(int argc, char* argv[])
{
	if (argc > 1)
	{
		Parser parser(argv[1]);
		Translator translator;

		std::string outputFileName = ExtractName(argv[1]).append(".hack");
		std::ofstream outputFile(outputFileName, std::ios::trunc);

		InstructionType currentInstructionType = parser.GetInstructionType();
		std::string binaryResult = "";
		while (parser.HasMoreLines())
		{
			parser.Advance();
			currentInstructionType = parser.GetInstructionType();
			switch (currentInstructionType)
			{
			case InstructionType::A_INSTRUCTION:
				//std::cout << "A Instruction: " << parser.ParseSymbol() << std::endl;
				binaryResult = "0";
				binaryResult.append(std::bitset<15>(std::stoi(parser.ParseSymbol())).to_string());
				break;
			case InstructionType::C_INSTRUCTION:
				//std::cout << "C Instruction: Dest = " << translator.TranslateDest(parser.ParseDest()) << " Comp = " << translator.TranslateComp(parser.ParseComp()) << " Jump = " << translator.TranslateJump(parser.ParseJump()) << std::endl;
				binaryResult = "111";
				binaryResult.append(translator.TranslateComp(parser.ParseComp()));
				binaryResult.append(translator.TranslateDest(parser.ParseDest()));
				binaryResult.append(translator.TranslateJump(parser.ParseJump()));
				break;
			case InstructionType::L_INSTRUCTION:
				std::cout << "L Instruction: " << parser.ParseSymbol() << std::endl;
				break;
			}

			std::cout << "Binary: " << binaryResult << std::endl;
			outputFile << binaryResult << "\n";
		}
	}
}
